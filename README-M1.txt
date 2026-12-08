Module 1 — Input and Data Processing

Build the standalone Module 1 validation harness:
    make clean
    make

Run against a CSV file:
    ./production_monitor tests/sample_input.csv output.txt

The current main.c is a temporary Module 1 test harness. It verifies CSV input
reading only. It does not create the final OEE report. The final integrated
application must connect analysis, control, and report modules before it can
be considered complete.
