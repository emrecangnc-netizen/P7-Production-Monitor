# Defect Log

Record each issue found during implementation, integration, or testing.

| ID | Date | Module | Description | Severity | Owner | Status | Resolution / evidence |
|---|---|---|---|---|---|---|---|
| INT-001 | 2026-12-08 | Integration / M1 | This repository snapshot does not contain `input.c`, `main.c`, or `Makefile`. Therefore the Module 1 implementation cannot be built or tested as part of the complete executable in this repository yet. | Medium | Module owners / integration lead | Open | Confirmed by checking the repository paths. Recheck after the integrated source files and Makefile are added. |

## Open specification question

R1 requires support for up to 500 records, but R2 restricts `hour` to 0–23 and requires strictly increasing hours. Together, those rules permit at most 24 records in one file. This is a specification ambiguity, not a code defect. Ask the instructor how to interpret it before changing either requirement.
