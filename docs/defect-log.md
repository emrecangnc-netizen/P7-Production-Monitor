# Defect Log

Record each issue found during implementation, integration, or testing.

| ID | Date | Module | Description | Severity | Owner | Status | Resolution / evidence |
|---|---|---|---|---|---|---|---|
| SPEC-001 | 2026-12-08 | Specification / M1 | R1 asks for up to 500 records, but R2 requires hour to remain in 0–23 and strictly increase. Those rules permit no more than 24 records per file. | Medium | Team / instructor clarification | Open | Retained MAX_RECORDS=500 and the specified hour validation. Raise the conflict with the instructor; do not silently change the requirements. |

## Test execution note

The standalone Module 1 CSV-reader harness compiled successfully and all 16 test cases documented in `docs/module1-test-plan.md` passed. The complete application has not yet been integrated: Modules 2–4 and the final reporting flow remain outside this test scope.
