# Register Allocator

Compiler register allocation tool based on web interference graphs and graph coloring.
Given live-range descriptions for program variables, the program builds live webs, constructs the interference graph, and assigns each web to a physical register or to memory.

## Input

The ranges file lists one live-range fragment per line:

```
sum: 7+,8,9,10-
i: 1+,2,3,4,5,6-
```

| Token | Meaning |
| --- | --- |
| `N+` | the value is defined at program point `N` |
| `N` | the value is live through program point `N` |
| `N-` | the value is last used at program point `N` |

The registers file defines the available register count and algorithm:

```
registers: 2
algorithm: basic
```

| Algorithm | Parameter | Behavior |
| --- | --- | --- |
| `basic` | none | simplification stack followed by greedy coloring |
| `spilling, K` | max spilled webs | spills high-degree webs until the graph can be colored or the limit is reached |
| `splitting, K` | max split operations | splits high-degree multi-fragment webs and retries coloring |
| `free` | none | DSATUR-style greedy coloring heuristic |

The configured register count is treated as an upper bound. The allocator tries `1, 2, ..., K` registers and keeps the first successful result.

## Output

The output lists the computed webs followed by the allocation:

```
webs: 3
web0: 1+,2,3,4,5,6-
web1: 9+,10,11,12+,12-,13,14-,20+
web2: 7+,8,9,10-
registers: 2
r0: web0
r0: web2
r1: web1
```

If allocation is not possible, the program reports `registers: 0` and assigns all webs to memory:

```
registers: 0
M: web0
M: web1
```

## Architecture

```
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

### RegisterConfig fields

| Field | Meaning |
| --- | --- |
| `registerCount` | maximum number of physical registers |
| `algorithm` | one of `basic`, `spilling`, `splitting`, or `free` |
| `parameter` | optional numeric parameter used by spilling and splitting |

### AllocationResult fields

| Field | Meaning |
| --- | --- |
| `success` | whether the selected strategy found a valid result |
| `registers` | mapping from web id to register index |
| `memoryWebs` | web ids assigned to memory |
| `messages` | warnings or errors to print |

## Interference and Coloring

Two webs interfere if they are live at the same program point. There is one boundary exception: if one web is last used (`-`) at the same line where another is defined (`+`), they do not interfere — the old value has been consumed before the new one needs storage.

The basic allocator follows the simplification approach:

1. Repeatedly remove vertices whose degree is smaller than the available register count and push them onto a stack.
2. If no such vertex exists, the algorithm fails (basic mode) or spills/splits a web and retries.
3. Pop vertices from the stack and assign the first register not used by an already-colored neighbor.

`spilling` removes high-degree webs from the graph and assigns them to memory before coloring the reduced graph.
`splitting` divides selected multi-fragment webs into smaller webs, rebuilds the interference graph, and retries.
`free` uses a DSATUR-style order: color the uncolored vertex with the most distinct neighboring colors, breaking ties by degree.

## WebBuilder Complexity

Let `F` be the number of fragments for one variable and `P` the maximum number of program points in a fragment.
Building all point sets costs `O(F * P log P)`.
Checking intersections against existing groups costs up to `O(F² * P)` in the worst case.

## Datasets

| Path | Contents |
| --- | --- |
| `datasets/provided/ranges/` | live-range inputs supplied for the assignment |
| `datasets/provided/registers/` | register configuration files |
| `datasets/output/` | generated allocation outputs |
| `datasets/input/` | additional development cases |
