# Verification Matrix

| Requirement | Owner module | Verification evidence | Status |
|---|---|---|---|
| R1 — Read hourly CSV records, up to stated capacity | Module 1 | Standalone input-reader harness accepted the original sample and three valid team test CSVs (24 records each). A 23-record file was rejected. The 500-record requirement conflicts with the 0–23 strictly increasing hour rule. | Partially verified — 24-record cases PASS; instructor clarification needed for 500-record interpretation |
| R2 — Validate field ranges, hour order, and performance limit | Module 1 | Standalone harness rejected invalid good count, duplicate hour, downtime 61, negative energy, >100% performance, extra column, blank row, NaN downtime, and infinite energy with required line diagnostics. Exact performance boundary was accepted. Missing file was rejected with a non-zero exit. | Verified for tested cases |
| R3 — Planned time and ideal cycle time | Module 2 | Requires Module 2 implementation / hand calculation | Not started |
| R4 — Availability, performance, quality, OEE, energy/unit | Module 2 | Requires Module 2 implementation / hand calculation | Not started |
| R5 — OEE class thresholds | Module 3 | Requires Module 3 implementation and exact threshold output tests | Not started |
| R6 — Energy flags | Module 3 | Requires Module 3 implementation and HIGH / OK / NO_OUTPUT tests | Not started |
| R7 — Whole-file summary | Module 4 | Requires Module 4 implementation and independent arithmetic check | Not started |
| R8 — Hourly report and summary counts | Module 4 | Requires Module 4 implementation and output-format comparison | Not started |

## Scope note

R1 and R2 verification above is limited to the standalone Module 1 input-reader harness. The complete integrated four-module application and output report have not been built or tested here.
