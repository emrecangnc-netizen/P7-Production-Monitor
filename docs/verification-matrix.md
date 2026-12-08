# Verification Matrix

| Requirement | Owner module | Verification evidence | Status |
|---|---|---|---|
| R1 — Read hourly CSV records, up to stated capacity | Module 1 | Test the original sample, valid 24-record files, and capacity after the integrated executable is available. The CSV datasets were preflight-checked for record count and field validity. | Blocked — `input.c`, `main.c`, and `Makefile` are absent from this repository snapshot |
| R2 — Validate field ranges, hour order, and performance limit | Module 1 | The invalid test file is expected to fail at physical line 3 because `good_units > total_units`. Boundary and other invalid cases still require execution against the integrated program. | Blocked — executable test cannot run in this repository snapshot |
| R3 — Planned time and ideal cycle time | Module 2 | Hand calculation | Not started |
| R4 — Availability, performance, quality, OEE, energy/unit | Module 2 | Hand calculation and output comparison | Not started |
| R5 — OEE class thresholds | Module 3 | Exact 85.00 and 60.00 threshold tests | Not started |
| R6 — Energy flags | Module 3 | HIGH / OK / NO_OUTPUT tests | Not started |
| R7 — Whole-file summary | Module 4 | Independent arithmetic check | Not started |
| R8 — Hourly report and summary counts | Module 4 | Output-format comparison | Not started |

## Verification note

A CSV dataset preflight is not the same as running the C program. Do not mark R1 or R2 as PASS until the complete executable has been built and the tests have been run against it.

The current repository also has an open integration item in `docs/defect-log.md` (INT-001). The project specification's 500-record capacity versus 0–23 strictly increasing hour rule remains an open clarification question.
