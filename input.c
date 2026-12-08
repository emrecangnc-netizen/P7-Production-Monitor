#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "input.h"

#define LINE_BUF_SIZE 512

static void reject_record(FILE *fp, int line_num, int *count) {
    fprintf(stderr, "ERROR: invalid record at line %d.\n", line_num);
    fclose(fp);
    *count = 0;
}

int read_records(const char *filename, Record records[], int *count) {
    if (filename == NULL || records == NULL || count == NULL) {
        fprintf(stderr, "ERROR: invalid arguments to read_records.\n");
        return 0;
    }

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "ERROR: cannot open input file '%s'.\n", filename);
        return 0;
    }

    *count = 0;
    char line[LINE_BUF_SIZE];
    int line_num = 0;
    int previous_hour = -1;

    if (fgets(line, sizeof(line), fp) == NULL) {
        reject_record(fp, 1, count);
        return 0;
    }
    line_num = 1;
    line[strcspn(line, "\r\n")] = '\0';
    if (strcmp(line, "hour,downtime_min,total_units,good_units,energy_kWh") != 0) {
        reject_record(fp, line_num, count);
        return 0;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        ++line_num;

        size_t len = strlen(line);
        if (len > 0 && line[len - 1] != '\n' && !feof(fp)) {
            int ch;
            while ((ch = fgetc(fp)) != '\n' && ch != EOF) {}
            reject_record(fp, line_num, count);
            return 0;
        }

        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            reject_record(fp, line_num, count);
            return 0;
        }
        if (*count >= MAX_RECORDS) {
            reject_record(fp, line_num, count);
            return 0;
        }

        Record rec;
        char extra;
        int parsed = sscanf(line, " %d , %lf , %d , %d , %lf %c",
                            &rec.hour, &rec.downtime_min,
                            &rec.total_units, &rec.good_units,
                            &rec.energy_kWh, &extra);
        if (parsed != 5) {
            reject_record(fp, line_num, count);
            return 0;
        }

        if (rec.hour < 0 || rec.hour > 23 || rec.hour <= previous_hour) {
            reject_record(fp, line_num, count);
            return 0;
        }
        if (!isfinite(rec.downtime_min) ||
            rec.downtime_min < 0.0 ||
            rec.downtime_min > PLANNED_MINUTES_PER_HOUR) {
            reject_record(fp, line_num, count);
            return 0;
        }
        if (rec.total_units < 0 || rec.good_units < 0 ||
            rec.good_units > rec.total_units) {
            reject_record(fp, line_num, count);
            return 0;
        }
        if (!isfinite(rec.energy_kWh) || rec.energy_kWh < 0.0) {
            reject_record(fp, line_num, count);
            return 0;
        }

        double run_time = PLANNED_MINUTES_PER_HOUR - rec.downtime_min;
        double required_time = (double)rec.total_units * IDEAL_CYCLE_MINUTES;
        if (required_time > run_time + DECIMAL_TOLERANCE) {
            reject_record(fp, line_num, count);
            return 0;
        }

        records[*count] = rec;
        ++(*count);
        previous_hour = rec.hour;
    }

    if (ferror(fp)) {
        fprintf(stderr, "ERROR: failed while reading input file '%s'.\n", filename);
        fclose(fp);
        *count = 0;
        return 0;
    }
    fclose(fp);

    if (*count < MIN_RECORDS) {
        fprintf(stderr, "ERROR: invalid record at line %d.\n", line_num + 1);
        *count = 0;
        return 0;
    }

    return 1;
}
