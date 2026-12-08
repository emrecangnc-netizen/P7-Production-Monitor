# Defect Log

Record each issue found during implementation, integration, or testing.

| ID | Date | Module | Description | Severity | Owner | Status | Resolution / evidence |
|---|---|---|---|---|---|---|---|
| SPEC-001 | 2026-12-08 | Specification / M1 | R1 asks for up to 500 records, but R2 requires hour to remain in 0–23 and strictly increase. Those rules permit no more than 24 records per file. | Medium | Team / instructor clarification | Open | Retained MAX_RECORDS=500 and the specified hour validation. Raise the conflict with the instructor; do not silently change the requirements. |

## Test execution note

Module 1 standalone CSV-reader tests were executed and their results are recorded in `docs/module1-test-plan.md`. The complete application has not yet been integrated: Modules 2–4 are not present in this repository snapshot, so end-to-end OEE report verification remains pending.
