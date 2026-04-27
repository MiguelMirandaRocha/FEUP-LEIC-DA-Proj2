# Register Allocation — Theory Reference

> Study guide for Programming Project II (DA, Spring 2026, L.EIC016)

---

## Table of Contents

1. [The Big Picture](#1-the-big-picture)
2. [Intermediate Representation (IR)](#2-intermediate-representation-ir)
3. [Control-Flow Graph (CFG)](#3-control-flow-graph-cfg)
4. [Live Ranges & Webs](#4-live-ranges--webs)
5. [Interference Graph](#5-interference-graph)
6. [Register Allocation via Graph Coloring](#6-register-allocation-via-graph-coloring)
7. [When K Registers Isn't Enough](#7-when-k-registers-isnt-enough)
8. [Key Terms Cheat Sheet](#8-key-terms-cheat-sheet)

---

## 1. The Big Picture

A CPU has a small number of very fast **registers** (e.g. `r0`, `r1`, `r2`...) and a large but slower **memory**. Register allocation is the compiler task of deciding which program variables get to live in a register — variables in registers make code run much faster.

**The full pipeline:**

```
High-level code
    → 3-address IR
    → Build CFG (basic blocks + edges)
    → Read live ranges from input
    → Merge live ranges into webs
    → Build interference graph
    → Color the graph (= assign registers)
    → Output register assignment
```

There are two complementary sub-problems:

- **Register assignment** — deciding *which* variables are worth putting in registers vs. leaving in memory.
- **Register allocation** — deciding *which* physical register (`r0`, `r1`, ...) each chosen variable maps to.

> **Key insight:** Two variables can share the same register if they are never needed at the same time. The goal is to find the **minimum number of registers** needed.

---

## 2. Intermediate Representation (IR)

The compiler works with **3-address instructions** — a simplified format where every operation has at most 3 "addresses" (variables or constants). Complex expressions are broken into steps with temporary variables (`t0`, `t1`, ...).

**Example — deconstructing a complex expression:**

```
// High-level source:
delta = (b*b) - (4*a*c)

// 3-address IR:
t0 = 4 * a
t1 = t0 * c
t2 = b * b
t3 = t2 - t1
delta = t3
```

### Instruction Categories

| Category | Examples | Notes |
|---|---|---|
| **Arithmetic / Logic** | `a = b + c`, `x = -y`, `a = b` | LHS always a variable. RHS can include a constant. |
| **Control-flow** | `if i >= n goto L2`, `goto L1`, `call myFunc, 2`, `ret t3` | Labels have the form `L1`, `L2`, etc. `putparam` / `getparam` are used for function arguments. |
| **Memory / Array** | `a = b`, `t1 = A[i]`, `A[t0] = y` | Scalar assignment = load then store. Only 1D arrays supported. |

---

## 3. Control-Flow Graph (CFG)

A CFG groups consecutive instructions into **basic blocks** — sequences where if the first instruction runs, all the others must run too. The edges between blocks show how control can flow (via jumps and branches).

### How to Find Basic Blocks — the "Leader" Rule

A **leader** is the first instruction of a basic block. There are three rules:

1. The very first instruction is always a leader.
2. Any instruction that is the **target** of a `goto` / conditional jump is a leader.
3. Any instruction that **immediately follows** a `goto` / conditional jump is a leader.

Each basic block = the leader + all following instructions, up to (but not including) the next leader. Edges are then drawn from the last instruction of each block to the leaders it can jump to.

### Worked Example

```
01   sum = 0          ← leader (rule 1: first instruction)
02   i = 0
03   t0 = n
04   L1: if i >= t0 goto L2   ← leader (rule 2: target of goto L1 on line 08)
05   t1 = A[i]
06   sum = sum + t1
07   i = i + 1
08   goto L1
09   L2: res = sum    ← leader (rule 2: target of goto L2; also rule 3: follows the goto on line 08)
```

**Basic blocks formed:**

- `BB1` — lines 01–03 (falls through to BB2)
- `BB2` — lines 04–08 (loops back to BB2 via `goto L1`; exits to BB3 when condition is true)
- `BB3` — line 09

**CFG edges:**
```
BB1 → BB2        (fall-through)
BB2 → BB2        (loop: goto L1)
BB2 → BB3        (when i >= t0)
```

---

## 4. Live Ranges & Webs

### What is a Live Range?

A variable's **live range** is the span of program points from where its value is **defined (written)** to the last point where that value is **used (read)**. After the last use, the register holding it can be freed.

A single variable can have **multiple live ranges** — for example, a loop variable that gets redefined on each iteration.

### What is a Web?

A **web** is the union of live ranges of the same variable that overlap at any program point. Overlapping ranges must stay in the same register because the value flows from one range into the other.

Live ranges that do *not* overlap can become **separate webs**, and potentially use different registers.

### Input File Format

The project provides live ranges in a text file. Each line is:

```
variable: startLine+, middleLine, ..., endLine-
```

| Marker | Meaning |
|---|---|
| `N+` | This live range starts at line N with a **definition** (write) of the variable. |
| `N-` | This live range ends at line N with a **use** (read). After this, the value is no longer needed. |
| `N` | Line N is inside the live range (intersection with another execution path) — no def or use here. |

**Example input file:**

```
# comment
sum: 7+,8,9,10-
i: 1+,2,3,4,5,6-
i: 9+,10,11,12-
i: 12+,13,14-
```

### Merging Rule ⚠️

If one live range **ends** on line N and another live range of the **same variable** starts on line N (e.g. `i = i + 1` both reads *and* writes `i`), **fuse them into one web**. The second range is just an extension of the first.

### Visual: Live Ranges for the Loop Example

```
Line:  01   02   03   04(L1) 05   06   07   08   09(L2)
        |    |    |     |     |    |    |    |     |
sum:   [+============================|==========-]
                                      (def)      (last use)

i:          [+===========|=====|====+|====|=====-]
            (def)    (loop back, merged at 04 and 07)

t1:                             [+===|-]
                                (def)(use at 06)
```

- `+` = definition (start of live range)
- `-` = last use (end of live range)
- shaded = variable is live

---

## 5. Interference Graph

### What is Interference?

Two webs **interfere** if there exists at least one program point where both are live at the same time. If they interfere, they **cannot share a register**.

The **interference graph** has:
- One **node** per web
- An **edge** between two nodes if those webs interfere

### The Subtlety About Interference ⚠️

Two webs do **not** interfere if one starts at the exact instruction where the other ends — *but only if* the start is a **definition** and the end is a **use** at that same instruction.

Think of it as: "Web A ends because it was just read; web B starts because it was just written at that same line — they don't actually overlap."

### Example

For the loop example, the three webs are:

- `web_0` → variable `i` (lives through the loop)
- `web_1` → variable `sum` (lives through the loop)
- `web_2` → variable `t1` (lives only for lines 05–06)

Interference relationships:

```
web_0 (i)  ──── web_1 (sum)    [interfere: both live during lines 04–08]
web_0 (i)  ──── web_2 (t1)     [interfere: both live during lines 05–07]
web_1 (sum) ---- web_2 (t1)    [do NOT interfere: sum ends where t1 already ended]
```

**Interference graph:**

```
   web_0 (i)
   /        \
  /          \
web_1 (sum)  web_2 (t1)
     (no edge between web_1 and web_2)
```

Minimum colors needed to color this graph = **2 registers**.

> `web_1` and `web_2` can share a register since they don't interfere. `web_0` needs its own register since it interferes with both.

---

## 6. Register Allocation via Graph Coloring

Register allocation reduces to **graph coloring**: assign a color (register) to every node (web) such that no two connected nodes share a color. The minimum number of colors needed = minimum registers required.

> This problem is **NP-complete**, so we use heuristics.

### The Greedy Algorithm

```
greedyGraphColoring(Graph G, int N):

  // --- Phase 1: Simplification ---
  while G is not empty:
    for each node n in G:
      if degree(n) < N:           // fewer neighbors than colors
        remove n from G
        push n onto stack S       // save for coloring later

    if all remaining nodes have degree >= N:
      select a node K to "spill"  // must go to memory
      remove K from G             // no color assigned to K

  // --- Phase 2: Coloring ---
  while S is not empty:
    n = pop from S
    assign n the lowest color not used by any of its neighbors
    // always succeeds: n had degree < N, so at most N-1 colors are blocked
```

**Key ideas:**

- Nodes popped in Phase 1 are "safe" — they will always receive a valid color in Phase 2 because they had fewer neighbors than there are colors.
- To find the **minimum N**, start with a small N and increment until coloring succeeds.
- Upper bound: `N ≤ max degree` in the original graph (at worst, each node gets its own color).
- "Removing" a node in Phase 1 can be implemented by disabling it (marking it inactive) rather than physically deleting it from the data structure.

---

## 7. When K Registers Isn't Enough

If the graph cannot be colored with K colors, there are two strategies to reduce the graph's complexity:

### Web Spilling

Remove a web from the graph entirely — its value is stored in **memory** instead of a register. This simplifies the graph so the remaining webs can be colored.

- The spilled web is assigned `M` (memory) in the output.
- **Cost:** memory load/store instructions must be added around every use/def of the spilled web.
- **Strategy:** spill the web that reduces interference the most — choosing poorly can force more spills.

```
algorithm: spilling, 2    // allow up to 2 webs to be spilled
```

### Web Splitting

Split one web into two or more smaller webs. The split webs have fewer connections in the interference graph, making coloring easier.

- At the split boundary, the compiler inserts save/restore instructions.
- **Cost:** extra instructions at each split point.
- **Strategy:** split at the point that most reduces the connectivity of the web.

```
algorithm: splitting, 2   // allow up to 2 webs to be split
```

> **Approach for both:** start with 1 spill/split and increase only if needed. The choice of *which* web to spill or split is critical for solution quality.

---

## 8. Key Terms Cheat Sheet

| Term | Plain English |
|---|---|
| **Basic block** | A straight-line sequence of instructions with no branches in the middle. |
| **CFG** | A graph of basic blocks connected by possible execution paths (jumps). |
| **Live range** | The program points where a specific value of a variable might still be needed. |
| **Web** | The union of overlapping live ranges for the same variable — what actually needs a register. |
| **Interference** | Two webs that are alive at the same time — they cannot share a register. |
| **Interference graph** | A graph with one node per web and edges between interfering webs. |
| **Graph coloring** | Assigning registers (colors) to webs (nodes) so no two adjacent nodes share a color. |
| **Spilling** | Committing a web to memory instead of a register to reduce interference. |
| **Splitting** | Breaking a web into smaller pieces to reduce its interference with other webs. |
| **Leader** | The first instruction of a basic block (found using the three leader rules). |
| **3-address instruction** | An IR instruction with at most 3 operands: `a = b op c`. |
| **`N+` marker** | Line N is where a live range begins (a definition/write). |
| **`N-` marker** | Line N is where a live range ends (a use/read — last one). |

## 9. IR Translation Nuances (Appendix A)

When translating high-level code to 3-address instructions, keep these translation rules in mind:

* **Function Calls & The Stack (LIFO):** Arguments are pushed to a stack. Because of this, the order of `getparam` instructions inside a function must be the **exact reverse** of the `putparam` instructions made by the caller.
* **Return Values:** * A `ret` instruction **without** an operand denotes returning from a procedure.
  * A `ret` instruction **with a single operand** (variable or temporary) denotes returning from a function.
* **Array Indexing Limits:** Array instructions only accept a single variable or constant (e.g., `A[i]` or `A[0]`). Complex indices must be conceptually deconstructed. For example, `A[i+1]` becomes `t0 = i + 1` followed by `A[t0]`.
* **Lazy Evaluation:** Complex boolean predicates (like `and` / `or`) might be translated into a series of conditional jumps to support "lazy evaluation," rather than evaluating the whole expression sequentially before branching.

---

## 10. Alternative Graph Coloring Concepts

While the simple greedy degree-based heuristic ($degree < N$) is standard, other theoretical approaches to explore for this NP-complete problem include analyzing:

* **Graph Planarity:** Determining if the graph can be drawn without crossing edges, which guarantees it can be colored with a small number of colors (e.g., 4 colors).
* **Node Partitioning:** Grouping nodes to divide and conquer the graph into smaller, easier-to-color subgraphs.
* **Articulation Nodes/Edges:** Identifying critical "bridges" in the graph. If these nodes or edges are removed (via splitting or spilling), it drastically reduces the graph's overall connectivity.

---

## 11. The Mechanics of Spilling

* **Graph Simplification:** When a web is spilled to memory, it is not just assigned a memory tag (`M`); it is conceptually **completely removed** from the interference graph, along with all of its incident edges. 
* **The Ripple Effect:** Removing a heavily connected (high-degree) node reduces the degree of its former neighbors. This "ripple effect" might suddenly drop their degrees below $N$, making the rest of the graph colorable with the available registers. Strategy is key: always spill the node that provides the maximum degree reduction for the most problematic neighbors.