/*
 * storage.h
 * ---------
 * Settings and helper functions for saving data to files.
 * All data is kept in CSV files ("Comma-Separated Values"): plain text files
 * where each line is one record and the values are separated by commas, e.g.
 *     1,admin@college.edu,admin123,admin,0
 */

/* Include guard: prevents this file from being processed twice. */
#ifndef STORAGE_H
#define STORAGE_H

/* <stdio.h> is the standard input/output library. We need it here because
   it defines the FILE type used in csv_write_field below. Angle brackets < >
   mean "a library that comes with C"; quotes " " mean "one of our own files". */
#include <stdio.h>

#define MAX_USERS     500                /* the most users the program will load at once */
#define MAX_NOTICES   500                /* the most notices the program will load at once */
#define MAX_CSV_FIELD 1000               /* the longest single value (between commas) we accept */
#define USERS_FILE    "data/users.csv"   /* where user accounts are saved */
#define NOTICES_FILE  "data/notices.csv" /* where notices are saved */

/* Makes sure the "data" folder and both CSV files exist.
   Returns 1 if everything is ready, 0 if something went wrong. */
int initialize_storage(void);

/* Splits one line of CSV text into separate values ("fields").
   - line:        the text to split
   - fields:      a 2D char array; fields[0] gets the 1st value, fields[1] the 2nd...
                  "char fields[][MAX_CSV_FIELD]" means "an array of strings, each
                  up to MAX_CSV_FIELD characters long"
   - max_fields:  the most values to read
   Returns how many values were found, or -1 if the line is broken. */
int csv_parse_line(const char *line, char fields[][MAX_CSV_FIELD], int max_fields);

/* Writes one value into a CSV file, adding quotes when the value contains
   a comma, a quote or a new line (so the file can still be read correctly).
   "const char *value" = a piece of text this function will only READ, not change. */
void csv_write_field(FILE *file, const char *value);

#endif /* STORAGE_H */
