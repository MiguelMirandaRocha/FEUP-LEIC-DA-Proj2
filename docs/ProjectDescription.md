# Programming Project II: Compiler Register Allocation Algorithms

[cite_start]**Course:** Analysis and Synthesis of Algorithms / Design of Algorithms (DA) [cite: 3, 34, 156]  
[cite_start]**Institution:** FEUP, Faculdade de Engenharia, Universidade do Porto [cite: 2, 33, 155]  
[cite_start]**Term:** Spring 2026 [cite: 4, 35, 157]  
[cite_start]**Due Date:** May 24, 2026, at 23:59 (PT time) [cite: 8, 17, 469]

---

## 1. Objectives
[cite_start]This programming assignment aims to expose students to the realistic implementation of algorithmic solutions, specifically approximation and heuristic approaches for NP-complete problems[cite: 9].

**Key Objectives:**
* [cite_start]Develop teamwork skills by working in groups of 2-3 students (3 preferred), fostering interpersonal and project management skills[cite: 11].
* [cite_start]Conceive and implement a compiler register allocation tool for use in a program's intermediate representation as part of a compiler back-end[cite: 12].
* [cite_start]Prepare and deliver a concise, 10-minute demo presentation to showcase developed functionalities and interfaces, while enhancing the ability to prioritize and communicate essential information[cite: 13, 14, 452].

---

## 2. Problem Motivation
[cite_start]The goal is to create a tool to explore various register allocation strategies in a compiler back-end[cite: 19]. [cite_start]The algorithm operates on an intermediate representation consisting of 3-address instructions mapping high-level constructs[cite: 20]. [cite_start]Register allocation is one of the most important compiler transformations, mapping variables to memory and/or registers to enhance performance[cite: 21, 22].



### 2.1 Intermediate Code Representation
Instructions are divided into three categories:
* [cite_start]**Basic Arithmetic/Logic Instructions:** Generic two-operand instructions (e.g., `a = b op c`), including unary operations and simple assignments[cite: 64, 486].
* [cite_start]**Control-Flow Instructions:** Generic control-transfer instructions such as (un)conditional jumps (`if pred goto L`) and `call`/`ret` instructions[cite: 65, 496].
* [cite_start]**Memory/Stack Operations:** Direct manipulation of scalar variables and single-dimension array operations (e.g., `x = A[t0]` or `A[t1] = y`)[cite: 73, 75].

### 2.2 Control-Flow-Graphs (CFG)
[cite_start]Compilers build a CFG where nodes consist of "basic blocks" (BB)—maximal sequences of instructions where, if the first is executed, all subsequent instructions in the block must execute[cite: 116, 117]. [cite_start]Edges represent explicit or implicit control transfer[cite: 119].



### 2.3–2.6 Register Allocation Concepts
* [cite_start]**Assignment vs. Allocation:** Register *assignment* decides which variables are mapped to (virtual) registers, while register *allocation* specifically maps variables to $K$ physical registers[cite: 172, 173].
* [cite_start]**Live Ranges and Webs:** "Global" register allocation algorithms operate on "live ranges" (from variable definition to its last use)[cite: 177]. [cite_start]A "web" is the union of live ranges for a given variable[cite: 210].
* [cite_start]**Interference Graph:** The algorithm constructs an interference graph where nodes represent webs and edges indicate that two webs coexist at any execution point[cite: 218].
* [cite_start]**Graph Coloring:** Register allocation is treated as a graph coloring problem, where the goal is to find the minimum number of colors (registers) such that no two interfering nodes share the same color[cite: 258, 259].

---

## 3. Problem Description and Interface

### 3.1 Input/Output
* [cite_start]**Live Ranges File:** A text file mapping each variable to its live ranges, using `+` to indicate the definition of a variable and `-` to indicate the end of a range[cite: 282, 287, 288].
* [cite_start]**Registers File:** Specifies the maximum number of registers ($N$) and the algorithm variant (`basic`, `spilling`, or `splitting`)[cite: 357, 361].
* [cite_start]**Output:** A human-readable format indicating the total registers used and the association of webs to registers (or `M` for memory if allocation is impossible)[cite: 364, 367].

### 3.2 Algorithms
* [cite_start]**Basic Graph Coloring:** A greedy algorithm that removes nodes with degree $< N$ and pushes them onto a stack, then assigns colors during the pop phase[cite: 322, 338].
* [cite_start]**Web Spilling:** If coloring is infeasible, select up to $K$ webs to "spill" to memory (remove node from graph)[cite: 428, 436].
* [cite_start]**Web Splitting:** Select up to $K$ webs to split into smaller sections, reducing graph connectivity to allow coloring with the provided register count[cite: 441, 442].

---

## 4. Organization of Work

| Task | Description | Points |
| :--- | :--- | :--- |
| **T1.1** | Develop Assignment Tool (CLI/Menu) | [cite_start]1.0 [cite: 403] |
| **T1.2** | Read and Parse Input Data | [cite_start]1.0 [cite: 410] |
| **T1.3** | Documentation (Doxygen) & Complexity Analysis | [cite_start]2.0 [cite: 417] |
| **T2.1** | Basic Register Allocation | [cite_start]4.0 [cite: 423] |
| **T2.2** | Register Allocation with Web Spilling | [cite_start]3.0 [cite: 427] |
| **T2.3** | Register Allocation with Web Splitting | [cite_start]3.0 [cite: 440] |
| **T2.4** | Custom Register Allocation | [cite_start]4.0 [cite: 446] |
| **T3.1** | Demo Presentation | [cite_start]2.0 [cite: 451] |

---

## 5. Turn-In Instructions
* [cite_start]**Zip File Name:** `DA2026_PRJ2_T<TN>_G<GN>.zip`, where `TN` is the "Turma" number and `GN` is the group number[cite: 458].
* [cite_start]**Required Content:** * `Code` folder (source code) [cite: 465]
    * [cite_start]`Documentation` folder (Doxygen HTML) [cite: 466]
    * [cite_start]Presentation file (PDF format) [cite: 466]
* **Late Penalty:** 10% penalty for up to 24 hours late; [cite_start]25% for up to 48 hours late[cite: 467]. [cite_start]No submissions accepted after 48 hours[cite: 468].