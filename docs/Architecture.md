# Architecture

The implementation is organized around a small pipeline:

```text
Input files
  -> LiveRangeParser
  -> WebBuilder
  -> RegistersParser
  -> AllocationService
  -> OutputWriter
```

## Application Layer

`Application` owns the command-line menu and batch flow.
It stores the loaded webs, the parsed `RegisterConfig`, and the latest `AllocationResult`.
It does not choose algorithms directly; that work is delegated to `AllocationService`.

## Parsing Layer

`LiveRangeParser` reads the ranges file and produces fragments grouped by variable name.
`RegistersParser` reads the register count and allocation algorithm into `RegisterConfig`.

`RegisterConfig` contains:

| Field | Meaning |
| --- | --- |
| `registerCount` | maximum number of physical registers |
| `algorithm` | one of `basic`, `spilling`, `splitting`, or `free` |
| `parameter` | optional numeric parameter used by spilling and splitting |

## Web and Graph Layer

`WebBuilder` merges overlapping fragments of the same variable into webs.
`InterferenceBuilder` creates the graph used by the coloring algorithms.
Each graph vertex stores a web id.
Each interference edge means the connected webs cannot use the same register.

## Allocation Layer

`AllocationService` is the entry point for allocation.
It tries register counts from `1` up to the configured maximum, builds the interference graph for each attempt, dispatches to the selected algorithm, applies the first successful coloring to the webs, and returns an `AllocationResult`.

`AllocationResult` contains:

| Field | Meaning |
| --- | --- |
| `success` | whether the selected allocation strategy found a valid result |
| `registers` | mapping from web id to register index |
| `memoryWebs` | web ids assigned to memory |
| `messages` | warnings or errors to print |

## Output Layer

`OutputWriter` receives the final webs and `AllocationResult`.
It writes the project output format either to standard output or to a file.

When batch mode receives a bare file name such as `output_basic.txt`, the file is written to `datasets/output/output_basic.txt`.
If the output argument already contains a directory, that path is used as provided.
