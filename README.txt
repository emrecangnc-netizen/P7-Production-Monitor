P7 — PRODUCTION LINE OEE AND ENERGY MONITOR
MODULE 1 DEVELOPMENT CHECKPOINT

Current build:
    make clean
    make

Current Module 1 validation run:
    ./production_monitor tests/sample_input.csv output.txt

IMPORTANT:
The current main.c is a temporary Module 1 input-reader test harness.
It checks CSV input and validation only. It currently does not write
output.txt and does not calculate OEE, energy per unit, classifications,
or the final summary.

The final project executable must integrate all four modules:
    input.c / input.h
    analysis.c / analysis.h
    control.c / control.h
    report.c / report.h

The final main.c and Makefile must be updated during full integration.

Input CSV columns:
    hour,downtime_min,total_units,good_units,energy_kWh

Module 1 tests and actual results:
    docs/module1-test-plan.md

Project verification matrix:
    docs/verification-matrix.md

Defect log:
    docs/defect-log.md
