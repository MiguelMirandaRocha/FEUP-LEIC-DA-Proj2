# Register Allocator

<p align="center">
  <img src="GraphColoring.png" width="400"/>
</p>

![Project Grade](https://img.shields.io/badge/Project_Grade-18.5%2F20*-1E90FF?style=for-the-badge&labelColor=21262d)
![Course](https://img.shields.io/badge/Course-DA-1E90FF?style=for-the-badge&labelColor=21262d)
![Course Grade](https://img.shields.io/badge/Course_Grade-17%2F20-1E90FF?style=for-the-badge&labelColor=21262d)
![Year](https://img.shields.io/badge/Year-2025%2F26-1E90FF?style=for-the-badge&labelColor=21262d)

## Project Description

As described on the [`ProjectDescription.pdf`](./ProjectDescription.pdf) this project is a compiler register allocation tool based on graph coloring and web interference theory. The project is based on strict rules and a pattern only described by my teacher for the live webs, however, the algorithmic implementation after these are built is pretty standard. 

This project was developed by myself (up202405484@up.pt) and Eduarda Magno (up202305236@up.pt) for the Design de Algoritmos (DA) course unit, FEUP, 2025/26.

> This repository is a personal mirror (with full commit history preserved) of the original group submission on the FEUP Repo.

## My Contribution

Since this project was done by just 2 people, we both had impact in most areas. However, I contributed mainly to the following:
- `LiveRangeParser` and `RegistersParser` (parsing live ranges and register configs);
- `WebBuilder` (building live webs from parsed ranges);
- `InterferenceBuilder` (constructing the interference graph);
- `CommandLineInterface`, interactive and batch modes;
- `BasicGraphColoring` and the shared `GraphColoringUtils`;
- Doxygen documentation.

Eduarda focused on the more advanced graph coloring strategies (`FreeGraphColoring`, `SpillingGraphColoring`, `SplittingGraphColoring`), error handling, the `OutputWriter`, and wiring batch mode to the allocation pipeline.

## Building

Requires CMake 3.13 or newer and a C++17 compiler.

```bash
cmake -S . -B build
cmake --build build
```

## Running

Interactive mode from the project root:

```bash
./build/myProg
```

Paths entered in the menu are relative to `build/`, so use paths like `../datasets/provided/ranges/ranges1.txt`.

Batch mode:

```bash
./build/myProg -b <ranges_file> <registers_file> [output_file]
```

If no output file is given, results are printed to standard output. If the output argument is only a filename (no directory), the file is written under `datasets/output/`.

## Documentation

This command generates or updates all documentation under `docs/doxygen/html/`:

```bash
doxygen Doxyfile
```

For the full API reference, open the docs in a browser:

```bash
# macOS
open docs/doxygen/html/index.html

# WSL
explorer.exe "$(wslpath -w docs/doxygen/html/index.html)"
```

## Demo — Batch Examples

All commands run from the project root. 

**Success — 2 registers, basic algorithm:**

```bash
./build/myProg -b datasets/provided/ranges/ranges1.txt datasets/provided/registers/registers2.txt
```

**Save results to file** (written to `datasets/output/`):

```bash
./build/myProg -b datasets/provided/ranges/ranges1.txt datasets/provided/registers/registers2.txt result.txt
```