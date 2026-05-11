# Provided datasets for the basic algorithm

| Range         | Registers        | Ideal allocation | Allocation        |
| ------------- | ---------------- | ---------------- | ----------------- |
| `ranges1.txt` | `registers2.txt` | 2 registers      | `allocation1.txt` |
| `ranges2.txt` | `registers2.txt` | 2 registers      | `allocation2.txt` |
| `ranges3.txt` | `registers2.txt` | 2 registers      | `allocation3.txt` |
| `ranges4.txt` | `registers1.txt` | 1 register       | `allocation4.txt` |
| `ranges5.txt` | `registers1.txt` | 1 register       | `allocation5.txt` |
| `ranges6.txt` | `registers3.txt` | 3 registers      | `allocation6.txt` |

## Output location

Generated allocation files should be written to `datasets/output/`.
For example:

```bash
./build/myProg -b datasets/provided/ranges/ranges1.txt datasets/provided/registers/registers2.txt output_basic.txt
```

writes:

```text
datasets/output/output_basic.txt
```

It is important to note that:
- The naming of webs in the output files can differ from the ones in your implementation.
- The specific registers assigned to each web may also vary.

These differences are expected, as multiple valid allocations can exist for the same problem, as long as they respect the register constraints and produce a correct allocation.
