# Register Allocator

Compiler register allocation tool based on web interference graphs and graph coloring.
Given live-range descriptions for program variables, the program builds live webs, constructs the interference graph, and assigns each web to a physical register or to memory.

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

## Group

Class 13, Group 6
Eduarda Magno - up202305236@up.pt
Miguel Rocha - up202405484@up.pt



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