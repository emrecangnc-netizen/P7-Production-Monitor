#ifndef INPUT_H
#define INPUT_H

#include "common.h"

/* Read and validate the CSV file. Returns 1 on success and 0 on failure. */
int read_records(const char *filename, Record records[], int *count);

#endif /* INPUT_H */
