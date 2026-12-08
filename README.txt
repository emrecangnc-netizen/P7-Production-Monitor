P7 - PRODUCTION LINE OEE AND ENERGY MONITOR

PURPOSE
Read hourly production and energy data from a CSV file and generate
an OEE and energy monitoring report.

BUILD
After all required C source files and the Makefile have been integrated:
    make

RUN
    ./production_monitor sample_input.csv output.txt

INPUT CSV FORMAT
    hour,downtime_min,total_units,good_units,energy_kWh

The first line is the CSV header. Keep the supplied sample_input.csv
unchanged.

REQUIRED PROJECT FILES
    common.h
    input.c, input.h
    analysis.c, analysis.h
    control.c, control.h
    report.c, report.h
    main.c
    Makefile

MODULE 1 DOCUMENTATION
    docs/module1-integration.md
    docs/module1-test-plan.md
    docs/verification-matrix.md
    docs/defect-log.md

NOTE
The build command cannot be verified in this repository snapshot until
the required source files and Makefile are present. Do not mark the
program as build-tested until it has been compiled and run.
