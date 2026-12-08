# Module 1 — Test Plan

Record each test's purpose and expected result before running it. The original `sample_input.csv` is a public starting test and must remain unchanged.

| Test | Input / condition | Expected result | Actual result | Status |
|---|---|---|---|---|
| Original sample | `sample_input.csv`; 24 valid hourly records | All records accepted | Not run: integrated executable is unavailable in this repository | BLOCKED |
| Perfect production | `perfect_hours.csv`; 24 hours, no downtime, 120 total and good units each hour | Accepted; downstream calculation should produce OEE 100.00% | CSV structure preflighted; C program not run | BLOCKED |
| OEE class limits | `class_limits.csv`; hour 0 has 102/120 good units; hour 1 has 72/120; no downtime | Accepted; downstream OEE values should be exactly 85.00% and 60.00% | CSV structure preflighted; C program not run | BLOCKED |
| Zero output | `zero_output.csv`; one hour has 60 min downtime and zero units; another has zero good units | Accepted when other fields satisfy validation | CSV structure preflighted; C program not run | BLOCKED |
| Invalid good count | `invalid_records.csv`; `good_units > total_units` on the second data record | Reject; print `ERROR: invalid record at line 3.` to stderr and exit non-zero | Invalid condition confirmed in CSV; C program not run | BLOCKED |
| Hour lower/upper boundaries | Hours 0 and 23 | Accepted when records are in increasing order | Not run: no executable available | BLOCKED |
| Hour order violation | Duplicate or decreasing hour | Reject the offending record | Not run: no dedicated CSV test yet and no executable available | BLOCKED |
| Downtime boundaries | 0 and 60 | Accepted if the performance rule is also satisfied | Not run: no executable available | BLOCKED |
| Downtime out of range | Below 0 or above 60 | Reject | Not run: no dedicated CSV test yet and no executable available | BLOCKED |
| Negative values | Negative unit count or energy | Reject | Not run: no dedicated CSV test yet and no executable available | BLOCKED |
| Performance boundary | `total_units * 0.5 == 60 - downtime_min` | Accepted | Not run: no dedicated CSV test yet and no executable available | BLOCKED |
| Performance above 100% | `total_units * 0.5 > 60 - downtime_min` | Reject | Not run: no dedicated CSV test yet and no executable available | BLOCKED |
| Missing file | Input path does not exist | Print file error and exit non-zero | Not run: no executable available | BLOCKED |
| Capacity | Maximum supported array capacity | Must not write outside the records array | Not run: capacity cannot be exercised without the implementation | BLOCKED |

## Team-created CSV files

The four required additional test files are present in the repository root at this stage:

- `perfect_hours.csv`
- `class_limits.csv`
- `zero_output.csv`
- `invalid_records.csv`

They have not yet been moved into a `tests/` directory because repository consolidation was postponed.

## Current test blocker

The repository snapshot does not contain `input.c`, `main.c`, or `Makefile`. Therefore the complete program cannot be built or executed here. CSV preflight checks confirm that the listed datasets contain the intended test conditions; they do not prove that the C implementation passes.

When the integrated source files and Makefile are available:
1. Build with `make`.
2. Run the program against the original sample and all four team-created CSV files.
3. Record the actual process result, stderr output, generated report, and final PASS/FAIL status.
4. Add dedicated test inputs for the boundary and invalid cases that do not yet have a CSV file.

Do not mark a test PASS until it has actually been run against the integrated program.
