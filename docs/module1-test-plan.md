# Module 1 — Test Plan

The Module 1 input-reader harness was compiled from this repository's `input.c`, `input.h`, `common.h`, `main.c`, and `Makefile` using GCC with strict warnings. The harness validates CSV reading only; it is not the complete four-module OEE report application.

| Test | Input / condition | Expected result | Actual result | Status |
|---|---|---|---|---|
| Original sample | `tests/sample_input.csv`, 24 valid records | Accept all 24 records | Exit 0; accepted 24 records | PASS |
| Perfect production | `tests/perfect_hours.csv`, 24 valid records | Accept all 24 records | Exit 0; accepted 24 records | PASS |
| OEE class limits | `tests/class_limits.csv`, 24 valid records | Accept all 24 records | Exit 0; accepted 24 records | PASS |
| Zero output | `tests/zero_output.csv`, valid zero-output scenarios | Accept all 24 records | Exit 0; accepted 24 records | PASS |
| Invalid good count | `tests/invalid_records.csv`, good_units > total_units on data row 2 | Reject at physical line 3 | Exit 1; `ERROR: invalid record at line 3.` | PASS |
| Duplicate / non-increasing hour | `tests/hour_order_bad.csv`, duplicate hour on data row 2 | Reject at physical line 3 | Exit 1; `ERROR: invalid record at line 3.` | PASS |
| Downtime out of range | `tests/downtime_bad.csv`, downtime_min = 61 | Reject at physical line 6 | Exit 1; `ERROR: invalid record at line 6.` | PASS |
| Negative energy | `tests/negative_energy.csv`, energy_kWh = -1 | Reject at physical line 9 | Exit 1; `ERROR: invalid record at line 9.` | PASS |
| Performance above 100% | `tests/performance_bad.csv`, required cycle time exceeds run time | Reject at physical line 10 | Exit 1; `ERROR: invalid record at line 10.` | PASS |
| Performance boundary | `tests/performance_boundary.csv`, required cycle time equals run time | Accept all 24 records | Exit 0; accepted 24 records | PASS |
| Fewer than 24 records | `tests/short.csv`, 23 data records | Reject; 24 records are required by MIN_RECORDS | Exit 1; `ERROR: invalid record at line 25.` | PASS |
| Extra CSV column | `tests/extra_column.csv`, 6 fields in one row | Reject malformed record | Exit 1; `ERROR: invalid record at line 4.` | PASS |
| Blank data row | `tests/blank_row.csv`, empty physical data row | Reject malformed record | Exit 1; `ERROR: invalid record at line 4.` | PASS |
| Non-finite downtime | `tests/nan_downtime.csv`, downtime_min = NaN | Reject the record | Exit 1; `ERROR: invalid record at line 5.` | PASS |
| Non-finite energy | `tests/infinite_energy.csv`, energy_kWh = infinity | Reject the record | Exit 1; `ERROR: invalid record at line 7.` | PASS |
| Missing input file | Non-existent path | Print file-open error; non-zero exit | Exit 1; file-open error printed | PASS |

## Required team-created CSV files

- `tests/perfect_hours.csv`
- `tests/class_limits.csv`
- `tests/zero_output.csv`
- `tests/invalid_records.csv`

The original sample was copied unchanged to `tests/sample_input.csv`.

## Additional validation CSV files

- `tests/hour_order_bad.csv`
- `tests/downtime_bad.csv`
- `tests/negative_energy.csv`
- `tests/performance_bad.csv`
- `tests/performance_boundary.csv`
- `tests/short.csv`
- `tests/extra_column.csv`
- `tests/blank_row.csv`
- `tests/nan_downtime.csv`
- `tests/infinite_energy.csv`

## Build and execution

The standalone Module 1 input-reader harness was compiled successfully using:

```sh
make clean
make
```

Compiler flags: `-std=c11 -Wall -Wextra -Werror -pedantic`.

All 16 cases above passed against the standalone input-reader harness. For valid CSVs, the harness reported 24 records accepted. For invalid CSVs, it returned a non-zero exit and emitted the expected diagnostic. The missing-file test emitted a file-open error and returned non-zero.

## Execution scope and limitation

The current `main.c` is a temporary Module 1 test harness. It calls `read_records()` and reports the number of accepted records. It does not create the final `output.txt` report and does not calculate Availability, Performance, Quality, OEE, energy per unit, classes, or summary data. The complete four-module program must replace this harness during integration.

The specification's R1 request for up to 500 records conflicts with R2's requirement that hour must be in the inclusive range 0–23 and strictly increase. Under both rules, at most 24 records are possible in one file. The implementation retains a 500-element buffer but validates hour according to R2. Ask the instructor how to interpret this ambiguity.
