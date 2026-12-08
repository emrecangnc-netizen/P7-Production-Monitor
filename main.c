#include <stdio.h>
#include "common.h"
#include "input.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s input.csv output.txt\n", argv[0]);
        return 1;
    }

    Record records[MAX_RECORDS];
    int count = 0;

    if (!read_records(argv[1], records, &count)) {
        return 1;
    }

    (void)argv[2];
    printf("Successfully read %d records.\n", count);
    return 0;
}
