# DataParser — Design Document

---

## Table of Contents

1. [Overview](#1-overview)
2. [Key Insight: What the Live Range Format Really Means](#2-key-insight-what-the-live-range-format-really-means)
3. [The CFG Branching Problem](#3-the-cfg-branching-problem)
4. [Data Structures](#4-data-structures)
5. [Function-by-Function Breakdown](#5-function-by-function-breakdown)
   - [trim](#51-trim)
   - [splitCSV](#52-splitcsv)
   - [getAllPoints](#53-getallpoints)
   - [extractRangesFromTokens](#54-extractrangesfromtokens)
   - [parseLine](#55-parseline)
   - [buildWebs](#56-buildwebs)
   - [parseLiveRangesFile](#57-parseliverangesfile)
6. [Design Decisions & Rejected Alternatives](#6-design-decisions--rejected-alternatives)
7. [Conclusions About the Live Range Format](#7-conclusions-about-the-live-range-format)

---

## 1. Overview

`DataParser` reads a live ranges file and produces a list of `Web` objects ready for interference graph construction. Its entire job is the pipeline:

```
text file  →  raw fragments per variable  →  merged webs
```

The public interface is a single static method:

```cpp
static bool parseLiveRangesFile(
    const std::string &path,
    std::vector<Web> &out,
    std::vector<std::string> &errors
);
```

Returns `true` and populates `out` whenever at least one valid variable was parsed, even if soft errors were encountered. Returns `false` only on hard failures (file not found, completely empty file).

---

## 2. Key Insight: What the Live Range Format Really Means

The input format uses three token types:

| Token | Meaning |
|-------|---------|
| `N+`  | Variable is **defined** (written) at IR line N. This starts a live range. |
| `N-`  | Variable has its **last use** (read) at IR line N. **The variable IS alive at line N** — it is being read there. It is only dead *after* this line. |
| `N`   | Variable is alive at IR line N — an internal point with no def or use (e.g. a loop-back intersection). |

The critical point is that `N-` does **not** mean "dead at N". It means "alive at N, dead from N+1 onwards". This matters for interference: if another variable is live at line N, it overlaps with a range ending at `N-`.

---

## 3. The CFG Branching Problem

The naive reading of the format assumes one live range per file line:

```
variable: N+, mid, ..., M-
```

This is correct for simple programs. But real IR has **Control-Flow Graphs** with branches. A single definition of a variable can reach multiple execution paths, each with a different last use. The format encodes this in two ways:

### Multi-line continuation (implicit, no `+`)

```
x: 1+,2,3,4,7
x: 7,8
x: 8,9-
```

These three lines describe **one continuous range** for the same value of `x` (defined at line 1). The continuation lines have no `+` because there is no new definition — execution simply flows forward. Each file line produces a separate `LiveRange` fragment; they are later merged into one web because their program-point sets overlap (they share points 7 and 8).

### Multiple branch endpoints (multiple `-` on one line)

```
i: 1+,2,3,4,5,6-,9-,10,11,12-
```

Here, `i` is defined at line 1 and the CFG branches. One path's last use is at line 6, another at line 9, another at line 12. All three `N-` values represent program points where `i` **is alive** (being read). Only the last `-` token closes the fragment's `end` field; earlier ones are demoted to midpoints so they remain in the live set. See [extractRangesFromTokens](#54-extractrangesfromtokens) for how this is handled.

### CFG branch with shared point (separate file lines)

```
x: 8,9-
x: 8,11,12,13-
```

After the range closes at `9-`, another entry for `x` begins with the bare midpoint `8`. This represents a second execution branch that diverges at the shared point `8` — the same value of `x` (from the earlier `1+` definition) is live on both paths. Because the two resulting fragments share point `8`, `buildWebs` merges them into one web via set intersection.

---

## 4. Data Structures

### `LiveRange`

```cpp
struct LiveRange {
    int start = -1;          // IR line of definition (N+), -1 if no explicit def on this fragment
    int end   = -1;          // IR line of last use (N-), -1 if no explicit end on this fragment
    std::vector<int> midpoints;  // all other live IR lines
};
```

`start` and `end` use `-1` as a sentinel meaning "not present on this fragment". This is needed because CFG continuation lines (e.g. `x: 7,8`) produce fragments with no `+` or `-` — just midpoints. The sentinel `-1` is never a valid IR line number (lines start at 1), so it is unambiguous.

**Why not `std::optional<int>`?** It is the more semantically correct C++ type, but introduces verbosity (`.has_value()`, `.value()`) throughout the code. `-1` achieves the same safety at the cost of a minor convention to remember.

### `Web`

```cpp
struct Web {
    int id;
    std::string varName;
    std::vector<LiveRange> ranges;   // all fragments that form this web
    int degree = 0;
    int color  = -1;
};
```

A web is the complete live region of one value of a variable, potentially assembled from many fragments. The `RegisterAllocator` later computes the full live-point set by unioning all points across all fragments.

---

## 5. Function-by-Function Breakdown

### 5.1 `trim`

```cpp
string DataParser::trim(const string &s)
```

Strips leading and trailing whitespace (`' '`, `'\t'`, `'\r'`, `'\n'`). Used on both the whole line and individual tokens. Handles the Windows line-ending `\r\n` automatically via `\r` inclusion, so files created on Windows parse correctly on Linux/macOS.

---

### 5.2 `splitCSV`

```cpp
vector<string> DataParser::splitCSV(const string &s)
```

Splits a string on commas and trims each token. Empty tokens (e.g. from trailing commas) are discarded. Returns a vector of clean, non-empty token strings like `["1+", "2", "3", "10-"]`.

---

### 5.3 `getAllPoints`

```cpp
std::set<int> DataParser::getAllPoints(const LiveRange& lr)
```

Returns the complete set of IR lines that a single `LiveRange` fragment is live at. This is used exclusively inside `buildWebs` for the intersection test.

The `-1` sentinel guard (`!= -1`) ensures that fragments with no explicit `start` or `end` (continuation lines) do not contribute a spurious `-1` to the point set. Only `midpoints` are always included unconditionally, since they are always real IR line numbers.

**Important distinction from `RegisterAllocator::liveLineSet`:** `getAllPoints` operates on a single fragment for merging purposes. `liveLineSet` operates on a whole `Web` (all its fragments combined) for interference purposes. Both apply the same `-1` guard for the same reason.

---

### 5.4 `extractRangesFromTokens`

```cpp
void DataParser::extractRangesFromTokens(
    const vector<string>& tokens, int lineNo,
    vector<LiveRange>& targetRanges, vector<string>& errors)
```

This is the core token processor. It processes one file line's worth of tokens and produces **one `LiveRange` fragment** that is appended to `targetRanges`.

**Token handling:**

- `N+` → sets `fragment.start`. Marks where this value of the variable was defined.
- `N-` → sets `fragment.end`, **but first** demotes any existing `fragment.end` to `fragment.midpoints`. This is the key to handling multiple branch endpoints on one line.
- `N` (bare) → appended directly to `fragment.midpoints`.

**The `-` demotion rule in detail:**

```cpp
int val = stoi(tok.substr(0, tok.size() - 1));
if (fragment.end != -1) fragment.midpoints.push_back(fragment.end);
fragment.end = val;
```

Consider `i: 1+,2,3,4,5,6-,9-,10,11,12-`:

| Token | Action | fragment state |
|-------|--------|---------------|
| `1+`  | start = 1 | start=1, end=-1, mid=[] |
| `2`   | mid += 2  | start=1, end=-1, mid=[2] |
| `3`   | mid += 3  | start=1, end=-1, mid=[2,3] |
| `4`   | mid += 4  | start=1, end=-1, mid=[2,3,4] |
| `5`   | mid += 5  | start=1, end=-1, mid=[2,3,4,5] |
| `6-`  | end was -1 → no demote; end = 6 | start=1, end=6, mid=[2,3,4,5] |
| `9-`  | end was 6 → demote: mid += 6; end = 9 | start=1, end=9, mid=[2,3,4,5,6] |
| `10`  | mid += 10 | start=1, end=9, mid=[2,3,4,5,6,10] |
| `11`  | mid += 11 | start=1, end=9, mid=[2,3,4,5,6,10,11] |
| `12-` | end was 9 → demote: mid += 9; end = 12 | start=1, end=12, mid=[2,3,4,5,6,9,10,11] |

Final fragment: `LR{start=1, end=12, mid=[2,3,4,5,6,9,10,11]}`  
Live set: `{1,2,3,4,5,6,9,10,11,12}` — all branch endpoints correctly included. ✓

The fragment is only appended to `targetRanges` if it has any non-sentinel content:

```cpp
if (fragment.start != -1 || fragment.end != -1 || !fragment.midpoints.empty())
    targetRanges.push_back(fragment);
```

This guards against empty lines that somehow reach this function.

---

### 5.5 `parseLine`

```cpp
void DataParser::parseLine(
    const string& line, int lineNo,
    map<string, vector<LiveRange>>& perVar,
    vector<string>& errors)
```

Handles one line of the input file:

1. Trims the line. Skips blank lines and comment lines (starting with `#`).
2. Finds the `:` separator. If absent, records an error and returns.
3. Splits into `varName` (left of `:`) and `pointsStr` (right of `:`).
4. Validates that `varName` is non-empty.
5. Calls `splitCSV` on `pointsStr`, then delegates to `extractRangesFromTokens`.

The resulting fragment is pushed directly into `perVar[varName]`. Because `perVar` is a `std::map`, the variable's fragment list accumulates across all file lines for that variable — this is what makes multi-line continuation work without any explicit "keep range open" state.

**Why no cross-line state?**  
An earlier implementation tracked an `activeRange` and `inRangeFlag` per variable across lines. This made the parser stateful and caused it to reject valid CFG-branch entries (the second `x:` line after a close was seen as invalid). The current design eliminates this entirely: each line is parsed independently into its own fragment, and the responsibility for merging is moved to `buildWebs` where it belongs semantically.

---

### 5.6 `buildWebs`

```cpp
vector<Web> DataParser::buildWebs(map<string, vector<LiveRange>> &perVar)
```

This is where fragments become webs. For each variable, it groups its fragments into webs using a **connected-components merge** based on live-point set intersection.

**Why intersection, not just adjacent boundary?**

The earlier implementation merged only when `next.start == prev.end` (adjacent boundary). This correctly handled loop variables like:

```
i: 9+,...,12-
i: 12+,...,14-
```

(merged at boundary 12). But it failed for CFG-branch cases like:

```
x: 1+,2,3,4,7    → fragment with live set {1,2,3,4,7}
x: 8,11,12,13-   → fragment with live set {8,11,12,13}
```

These two share no boundary (neither 7==8 nor the other way around). But they share point 8 via intermediary fragments, so they belong to the same web. The intersection approach handles both cases uniformly.

**Algorithm:**

```
for each fragment F of variable V:
    compute live-point set S(F)
    find all existing groups G_i whose ANY fragment intersects S(F)

    if no groups intersect:
        create new group containing just F

    else:
        merge F and all intersecting groups into the first intersecting group
        (the other groups are cleared to mark them as absorbed)

for each non-empty group:
    create a Web with that group's fragments
```

**Transitivity** is handled naturally: if fragment A intersects group 1 and group 2, both groups are merged into one. A cleared group (`.clear()`) is skipped at the final Web-creation step via the `if (group.empty()) continue` guard.

**Example — ranges2.txt variable `x`:**

```
frag0 {1,2,3,4,7}   → new group 0: [frag0]
frag1 {7,8}          → intersects group 0 (via 7) → group 0: [frag0, frag1]
frag2 {8,9}          → intersects group 0 (via 8, from frag1) → group 0: [frag0, frag1, frag2]
frag3 {8,11,12,13}   → intersects group 0 (via 8, from frag1) → group 0: [frag0, frag1, frag2, frag3]
```

Result: one web for `x` covering all live points `{1,2,3,4,7,8,9,11,12,13}`. ✓

---

### 5.7 `parseLiveRangesFile`

```cpp
bool DataParser::parseLiveRangesFile(
    const string &path,
    vector<Web> &out,
    vector<string> &errors)
```

The public entry point. Orchestrates the full pipeline:

1. Opens the file. On failure → push error, return `false`.
2. Iterates lines, calling `parseLine` for each. All soft errors (malformed tokens, missing separators) are collected into `errors` but do not stop parsing.
3. If `perVar` is empty after reading the whole file → no valid data at all → push error, return `false`.
4. Calls `buildWebs` and writes result into `out`.
5. Returns `true`.

**Why return `true` even when `errors` is non-empty?**  
The earlier implementation returned `errors.empty()`. This caused the entire parse to be reported as failed even when most of the file was valid and the webs in `out` were perfectly usable. A file with one malformed token should not discard every valid web built from the rest of the file. The caller can inspect `errors` to decide how to handle warnings.

The only `false` returns are hard failures: file cannot be opened, or not a single variable was successfully parsed.

---

## 6. Design Decisions & Rejected Alternatives

### Stateless per-line parsing vs. stateful cross-line tracking

**Rejected:** Track `inRangeFlag` and `activeRange` per variable across calls to `parseLine`. This was the original implementation. It correctly handled multi-line continuation but rejected valid CFG-branch entries (a bare number after a closed range was an error) and was complex to reason about.

**Chosen:** Each file line → one independent fragment. No cross-line state. Merging is deferred entirely to `buildWebs`. Simpler, and correct for all CFG patterns.

### Fragment-based merging vs. point-set union

**Rejected:** Merge all points from all fragments into a single flat set per variable and treat each variable as always having one web. This loses the information that some variables genuinely have multiple non-overlapping live ranges (e.g. `i: 1+,...,6-` and `i: 9+,...,12-` in the loop example are separate webs until the merge rule is applied correctly).

**Chosen:** Build fragments first, then merge by intersection. Non-overlapping fragments produce separate webs naturally.

### `std::optional<int>` vs. `-1` sentinel

**Rejected:** `std::optional<int>` for `start` and `end`. Semantically more correct, but verbose throughout the codebase.

**Chosen:** `-1` sentinel. IR line numbers start at 1, so `-1` is unambiguously "not present". Every consumer guards with `!= -1` before using the value.

---

## 7. Conclusions About the Live Range Format

After working through all the dataset files provided, several non-obvious properties of the format emerged:

1. **`N-` means alive AT N, not dead at N.** The variable is being read at that line. It must appear in the live set. Dropping it (as an earlier intermediate bug did) causes missed interferences.

2. **Multiple `-` on one line are all live points.** Only the last one is the "canonical" range end stored in `fragment.end`; earlier ones are demoted to midpoints. The live set is the same either way — all of them count.

3. **A line without `+` or `-` (bare midpoints) is a valid continuation fragment.** It arises from CFG control flow where execution passes through a program point without a definition or final use there. It produces a fragment with `start=-1` and `end=-1` containing only midpoints. This fragment is real and must participate in web merging.

4. **Multiple separate file entries for the same variable are not always separate webs.** They form one web if their live-point sets intersect at any point. This covers both the simple boundary-merge case (`end == next.start`) and the CFG-branch case (shared interior point).

5. **The dataset files contain intentionally complex inputs.** Files like `ranges2.txt` and `ranges3.txt` encode CFG branching scenarios. They are valid inputs that must produce correct allocations, not error cases.
