# Module 1 — Input and Data Processing
## Integration Lead contract

### Responsibility

Module 1 reads hourly CSV records, validates them, and returns clean raw records to the later modules. It does not calculate OEE or decide hourly classes/energy flags.

Owner files: `input.c` and `input.h`. Shared file: `common.h`.

### Input format

The CSV header and field order are fixed:

`hour,downtime_min,total_units,good_units,energy_kWh`

The supplied sample file contains 24 data records. The required files and field order must not be changed.

### Validation rules from the project handout

Reject a record when:
1. `hour` is outside 0–23.
2. `hour` does not increase compared with the previous record.
3. `downtime_min` is outside 0–60.
4. `total_units` or `good_units` is negative.
5. `good_units` is greater than `total_units`.
6. `energy_kWh` is negative.
7. `total_units * 0.5` minutes is greater than run time `60 - downtime_min` (performance above 100%).

Invalid-input behavior:
- Print one error line to stderr: `ERROR: invalid record at line N.`
- N is the physical line number in the file; the header is line 1.
- Stop with a non-zero exit code.
- Do not generate a normal report.

If the input file cannot be opened, print an error and stop with a non-zero exit code.

The handout requires a tolerance of 0.0001 when comparing calculated decimal values with limits. Do not round during calculation/validation.

### Proposed interface

```c
int read_records(const char *filename, Record records[], int *count);
```

This proposal is reflected in `input.h`. Confirm it with the Module 1 leader and the `main.c` owner before treating it as final.

### Shared data structure

`common.h` currently proposes:

```c
typedef struct {
    int hour;
    double downtime_min;
    int total_units;
    int good_units;
    double energy_kWh;
} Record;
```

The unit-count fields are integers. Downtime and energy use double precision; the handout does not explicitly say downtime must be a whole number.

### Integration checks

- All modules include `common.h`.
- No module defines a second, conflicting `Record` type.
- The function prototype in `input.h` exactly matches the definition in `input.c`.
- `main.c` stops when input reading fails; analysis, control, and report are not called after failure.
- Invalid data produces one diagnostic only and no normal output report.
- The original `sample_input.csv` remains unchanged.
- Keep the shared interface stable; discuss changes before merging.

### Specification issue to raise with the instructor

R1 says the program must work with up to 500 records. R2 says every `hour` must be 0–23 and must increase. Together, these rules permit no more than 24 records in one file. Ask whether the 500-record capacity is intended for multiple days (which would require a different hour rule) or whether the hour range/order rule should be interpreted differently. Do not silently change either rule.

### Completion evidence

Module 1 is complete only when its implementation has been reviewed and the valid, boundary, and invalid test cases in `module1-test-plan.md` have recorded actual results.
