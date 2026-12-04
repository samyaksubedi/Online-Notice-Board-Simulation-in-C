#ifndef STORAGE_H
#define STORAGE_H

#include <stdio.h>

#define MAX_USERS 500
#define MAX_NOTICES 500
#define MAX_CSV_FIELD 1000
#define USERS_FILE "data/users.csv"
#define NOTICES_FILE "data/notices.csv"

int initialize_storage(void);
int csv_parse_line(const char *line, char fields[][MAX_CSV_FIELD], int max_fields);
void csv_write_field(FILE *file, const char *value);

#endif
