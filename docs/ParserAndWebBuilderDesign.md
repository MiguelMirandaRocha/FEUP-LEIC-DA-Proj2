# Parser and Web Builder Design

This note summarizes the parsing and web-construction pipeline implemented in `LiveRangeParser` and `WebBuilder`.

## Pipeline

```text
ranges file
  -> LiveRangeParser
  -> map<variable, vector<LiveRange>>
  -> WebBuilder
  -> vector<Web>
```

`LiveRangeParser` is responsible only for reading and validating the text format.
`WebBuilder` receives parsed fragments and merges them into webs.
Register configuration is parsed separately by `RegistersParser` into `RegisterConfig`.

## LiveRangeParser

The parser reads one non-comment line at a time.
Each line must have this shape:

```text
variable: point,point,point
```

The parser stores:

| Field | Source token |
| --- | --- |
| `start` | token ending in `+` |
| `midpoints` | plain numeric tokens |
| `ends` | tokens ending in `-` |

Errors are collected in a vector instead of throwing exceptions so the command-line interface can report all parsing issues at once.

## WebBuilder

For each variable, `WebBuilder` compares the set of program points in each fragment.
Fragments are placed in the same web when their point sets intersect.

This matches the assignment rule that overlapping live ranges for the same variable belong to the same live web.

The builder assigns stable integer ids as webs are produced.
These ids are used as vertex labels in the interference graph and in the final output.
The helper grouping structure used during merging is private to `WebBuilder.cpp`; it is not part of the public model.

## Complexity

Let `F` be the number of fragments for one variable and `P` the maximum number of program points in a fragment.
Building all point sets costs `O(F * P log P)`.
Checking intersections against existing groups costs up to `O(F^2 * P)` in the worst case.
