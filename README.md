# Register Allocator

Compiler register allocation tool based on web interference graphs and graph coloring.
Given live-range descriptions for program variables, the program builds live webs, constructs the interference graph, and assigns each web to a physical register or to memory.

## Building

Requires CMake 3.10 or newer and a C++17 compiler.

```bash
cmake -S . -B build
cmake --build build
```

The main executable is `build/myProg` on Linux/macOS. With some Windows generators it may be placed under `build/Debug/myProg.exe`.

## Running

Interactive mode:

```bash
./build/myProg
```

Batch mode:

```bash
./build/myProg -b <ranges_file> <registers_file> [output_file]
```

If no output file is provided, the allocation is printed to standard output. Error messages are written to the console.
When the output argument is only a file name, the file is written under `datasets/output/`.

Example:

```bash
./build/myProg -b datasets/provided/ranges/ranges1.txt datasets/provided/registers/registers2.txt output_basic.txt
```

This writes `datasets/output/output_basic.txt`.

## Input

The ranges file lists one live-range fragment per line:

```text
sum: 7+,8,9,10-
i: 1+,2,3,4,5,6-
```

Token meanings:

| Token | Meaning |
| --- | --- |
| `N+` | the value is defined at program point `N` |
| `N` | the value is live through program point `N` |
| `N-` | the value is last used at program point `N` |

The registers file defines the available register count and algorithm:

```text
registers: 2
algorithm: basic
```

Supported algorithms:

| Algorithm | Parameter | Behavior |
| --- | --- | --- |
| `basic` | none | simplification stack followed by greedy coloring |
| `spilling, K` | max spilled webs | spills high-degree webs until the graph can be colored or the limit is reached |
| `splitting, K` | max split operations | splits high-degree multi-fragment webs and retries coloring |
| `free` | none | DSATUR-style greedy coloring heuristic |

The configured register count is treated as an upper bound. The allocator tries to find the smallest number of registers that can satisfy the selected strategy, testing `1..registers`.

## Output

The output starts with the computed webs, then lists the allocation:

```text
webs: 3
web0: 1+,2,3,4,5,6-
web1: 9+,10,11,12+,12-,13,14-,20+
web2: 7+,8,9,10-
registers: 2
r0: web0
r0: web2
r1: web1
```

If allocation is not possible for the chosen algorithm and register count, the program reports `registers: 0` and assigns all webs to memory:

```text
registers: 0
M: web0
M: web1
```

## Architecture

```text
main.cpp
  Application
    LiveRangeParser      -> map<variable, vector<LiveRange>>
    RegistersParser      -> RegisterConfig
    WebBuilder           -> vector<Web>
    AllocationService
      InterferenceBuilder  -> Graph<int> where each vertex is a web id
      GraphColoring        -> AllocationResult
    OutputWriter         -> stdout or datasets/output
```

Main components:

| Component | Responsibility |
| --- | --- |
| `LiveRangeParser` | parses live-range fragments grouped by variable |
| `RegistersParser` | parses `RegisterConfig`, including algorithm type and parameter |
| `WebBuilder` | merges overlapping fragments of the same variable into webs |
| `InterferenceBuilder` | adds an edge between webs that are live at the same program point |
| `AllocationService` | builds the interference graph, dispatches the selected algorithm, and returns `AllocationResult` |
| `BasicGraphColoring` | implements the simplification-stack coloring algorithm |
| `SpillingGraphColoring` | removes selected webs to memory before coloring the reduced graph |
| `SplittingGraphColoring` | splits selected webs into smaller derived webs before coloring |
| `FreeGraphColoring` | applies an independent DSATUR-style heuristic |
| `OutputWriter` | writes the required allocation format from `AllocationResult` |
| `Application` | coordinates parsing, allocation, menu flow, and batch mode |

Key shared types:

| Type | Purpose |
| --- | --- |
| `RegisterConfig` | register count, selected algorithm, and optional algorithm parameter |
| `AllocationResult` | success flag, register assignments, memory assignments, and messages |
| `LiveRange` | one parsed live-range fragment |
| `Web` | one merged live web and its assigned color |

## Datasets

| Path | Contents |
| --- | --- |
| `datasets/provided/ranges/` | live-range inputs supplied for the assignment |
| `datasets/provided/registers/` | register configuration files |
| `datasets/output/` | generated allocation outputs |
| `datasets/input/` | additional development cases |
