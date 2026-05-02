# Register Allocator

Compiler register allocation tool using interference graph coloring.
Given live-range descriptions of program variables, it builds a web interference graph and assigns physical registers via graph coloring.

---

## Building

Requires CMake ≥ 3.13 and a C++17 compiler.

```bash
cmake -S . -B build
cmake --build build
```

The main executable is `build/myProg`.
If `test_parser.cpp` is present locally, a `build/test_parser` target is also built.

---

## Running

### Interactive menu
```bash
./build/myProg
```

### Batch mode
```bash
./build/myProg -b <ranges_file> <registers_file> [output_file]
```
If no output file is given, results are printed to stdout. Errors go to stderr.

**Example:**
```bash
./build/myProg -b datasets/ProfessorInput/ranges/ranges1.txt datasets/ProfessorInput/registers/registers2.txt out.txt
```

## Architecture

```
main.cpp
  └── Application::run() / runBatch()
        ├── LiveRangeParser    → map<varName, vector<LiveRange>>
        ├── RegistersParser    → numRegisters, algorithm, algoParam
        ├── WebBuilder         → vector<Web>
        ├── InterferenceBuilder→ Graph<int>  (node = web id)
        ├── [Coloring algorithm]
        └── OutputWriter       → file / stdout
```

### Key types (`include/Types.h`)
| Type | Fields |
|------|--------|
| `LiveRange` | `start` (def line), `ends` (use lines), `midpoints` |
| `Web` | `id`, `varName`, `vector<LiveRange> ranges`, `color` |
| `WebGroup` | intermediate merge helper used by WebBuilder |

### Components

**`LiveRangeParser`** — reads the ranges file line by line, produces raw `LiveRange` fragments grouped by variable name.

**`WebBuilder`** — merges fragments of the same variable into webs. Two fragments merge if their sets of program points (start + ends + midpoints) share at least one line. Uses a union-find-style greedy merge.

**`InterferenceBuilder`** — compares every pair of webs. Two webs interfere if they share a program point that is *not* a pure def/use handoff (i.e., one ends with a use and the other starts with a definition on the same line — that does not count as interference). Builds a bidirectional `Graph<int>`.

**`BasicGraphColoring`** — simplification phase only. Repeatedly removes nodes whose current degree is `< N`, pushing them onto a stack and decrementing neighbor degrees. Fails immediately if no node can be removed (all degrees ≥ N). Delegates the coloring phase to `GraphColoringUtils::colorStack`.

**`GraphColoringUtils`** — shared coloring phase. Pops nodes from the stack and assigns the lowest color not already used by any already-colored neighbor. Reused by all coloring algorithm variants.

**`CommandLineInterface`** — static helpers for interactive menu I/O: `printMenu`, `printWebs`, `printErrors`, `readInt`, `readString`.

**`Application`** — orchestrator. Holds `webs_`, `errors_`, and load-state flags. `run()` drives the interactive menu; `runBatch()` (in `main.cpp`) drives headless execution.

---

## Missing / not yet implemented

### `OutputWriter` (`src/OutputWriter.cpp`, `include/OutputWriter.h`)
Writes the final allocation to a file (or stdout) in the format:
```
webs: N
web0: 1+,2,3-
...
registers: K
r0: web0
M: web2
```
Will be called by `Application::exportResults()` and `Application::printResults()`, which are currently stubs.

### Spilling algorithm (`SpillingGraphColoring`)
Handles the case where `basicColoring` gets stuck. Instead of failing, it selects up to K webs (controlled by `algoParam` from the registers file) to spill to memory, removes them from the graph, and retries coloring on the reduced graph. Will call `GraphColoringUtils::colorStack` for the coloring phase, same as the basic algorithm.

### Splitting algorithm (`SplittingGraphColoring`)
Similar to spilling but instead of removing a web entirely, it splits it into two shorter sub-webs, reducing interference. Up to K webs may be split (controlled by `algoParam`). Also reuses `GraphColoringUtils::colorStack`.

### Free algorithm (`FreeGraphColoring`)
Custom allocation strategy — no constraints beyond correctness (no two interfering webs may share a register). Also plugs into `GraphColoringUtils::colorStack`.

### Coloring dispatch in `Application`
Menu cases 4 and 5 (and batch mode after loading) need to:
1. Call `InterferenceBuilder::build(webs_)`
2. Dispatch to the correct coloring class based on `lastAlgo_`
3. Write results via `OutputWriter`

---

## Datasets

| Path | Contents |
|------|----------|
| `datasets/ProfessorInput/ranges/` | Reference live-range inputs |
| `datasets/ProfessorInput/registers/` | Reference register configs (1, 2, 3 registers, basic) |
| `datasets/ProfessorInput/output/` | Expected reference outputs |
| `datasets/input/LR1–LR15.txt` | Development test inputs covering standard cases and edge cases (non-interference boundary, K3/K4 cliques, same-line fusion, disjoint webs, dead variables) |
