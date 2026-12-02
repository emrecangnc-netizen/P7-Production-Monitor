# P7 - Production Line OEE and Energy Monitor

A command-line C program that reads hourly production and energy data from a factory line, calculates OEE and energy per good unit, classifies each hour, and writes a text report.

## Build and run

```sh
make
./production_monitor sample_input.csv output.txt
```

The build becomes available after the team integrates all four modules and `main.c`.

## Required project files

- `common.h` — shared constants, types, and enums
- `input.c`, `input.h` — Module 1: CSV input and validation
- `analysis.c`, `analysis.h` — Module 2: engineering calculations
- `control.c`, `control.h` — Module 3: OEE and energy decisions
- `report.c`, `report.h` — Module 4: report and summary
- `main.c` — calls modules in order
- `Makefile` — builds `production_monitor`

## Input CSV

The columns must appear in this exact order:

`hour,downtime_min,total_units,good_units,energy_kWh`

The first line is a header. The original `sample_input.csv` is included and must not be modified.

## Week 9 focus: Module 1

The current repository contains the shared-type/interface proposal, the Module 1 integration contract, and validation test data. The Module 1 implementation is not marked complete until it is written, reviewed, and tested.

See:
- [Module 1 integration contract](docs/module1-integration.md)
- [Module 1 test plan](docs/module1-test-plan.md)
- [Verification matrix](docs/verification-matrix.md)
- [Defect log](docs/defect-log.md)

## Open specification question

The project specification asks for up to 500 records, while also requiring every hour to be between 0 and 23 and strictly increasing. Those rules allow at most 24 records in a single file. The team should ask the instructor how to interpret this before designing tests for more than 24 records.
