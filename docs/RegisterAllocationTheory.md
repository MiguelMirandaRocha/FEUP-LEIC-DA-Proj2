# Register Allocation Notes

This project models register allocation as graph coloring.

## Live Ranges and Webs

A live range describes the program points where one value may still be needed.
The input format uses three point markers:

| Marker | Meaning |
| --- | --- |
| `N+` | value is defined at program point `N` |
| `N` | value is live through program point `N` |
| `N-` | value is last used at program point `N` |

Fragments for the same variable are merged into a web when they share at least one program point.
The resulting web represents one value-lifetime unit for allocation.

## Interference Graph

Each web becomes one vertex in the interference graph.
An edge is added when two webs are live at the same program point.

There is one boundary exception: if one web is last used at a line where another web is defined, that def/use handoff does not create interference. The old register value has already been consumed before the new value needs storage.

## Coloring

`AllocationService` coordinates allocation. It receives the current webs and a `RegisterConfig`, builds the interference graph, calls the selected algorithm, and returns an `AllocationResult`.
The register count in `RegisterConfig` is treated as an upper bound: allocation is attempted with `1, 2, ..., K` registers, and the first successful result is kept.

The basic allocator follows the simplification approach described in class:

1. Repeatedly remove vertices whose current degree is smaller than the available register count.
2. Push removed vertices onto a stack.
3. Pop vertices and assign the first register not used by an already-colored neighbor.
4. If no vertex can be removed during simplification, the basic algorithm fails.

The alternative algorithms reuse the same correctness condition: adjacent webs cannot share a register.

The final `AllocationResult` stores both register assignments and memory assignments. This is important for spilling, because an allocation can succeed even when selected webs are intentionally assigned to memory.

## Limited Register Strategies

`spilling` removes selected webs from the graph and assigns them to memory.
The current heuristic spills high-degree webs first, because they constrain the coloring the most.

`splitting` divides selected multi-fragment webs into smaller webs, then rebuilds the interference graph.
The goal is to reduce overlap enough for the graph to become colorable.

`free` uses a DSATUR-style greedy order: it colors the uncolored vertex with the largest number of distinct neighboring colors, breaking ties by degree.
