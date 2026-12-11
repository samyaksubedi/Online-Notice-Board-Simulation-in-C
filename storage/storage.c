#include "storage.h"

#include <direct.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

static int ensure_file(const char *path, const char *header) {
    FILE *file = fopen(path, "r");
    if (file) { fclose(file); return 1; }
    file = fopen(path, "w");
    if (!file) { perror(path); return 0; }
    fputs(header, file); fclose(file); return 1;
}

int initialize_storage(void) {
    if (_mkdir("data") != 0 && errno != EEXIST) { perror("data"); return 0; }
    return ensure_file(USERS_FILE, "id,email,password,role,first_login\n") &&
           ensure_file(NOTICES_FILE, "id,title,description,created_at,updated_at\n");
}

int csv_parse_line(const char *line, char fields[][MAX_CSV_FIELD], int max_fields) {
    int count = 0, quoted = 0;
    size_t pos = 0;
    const char *p = line;
    while (*p && count < max_fields) {
        pos = 0; quoted = 0;
        if (*p == '"') { quoted = 1; p++; }
        while (*p) {
            if (quoted && *p == '"' && p[1] == '"') { if (pos + 1 < MAX_CSV_FIELD) fields[count][pos++] = '"'; p += 2; }
            else if (quoted && *p == '"') { p++; quoted = 0; break; }
            else if (!quoted && (*p == ',' || *p == '\n' || *p == '\r')) break;
            else { if (pos + 1 < MAX_CSV_FIELD) fields[count][pos++] = *p; p++; }
        }
        if (quoted) return -1;
        fields[count][pos] = '\0'; count++;
        if (*p == ',') p++;
        else { while (*p == '\n' || *p == '\r') p++; if (*p) return -1; break; }
    }
    return count;
}

void csv_write_field(FILE *file, const char *value) {
    const char *p;
    int quote = strpbrk(value, ",\"\n\r") != NULL;
    if (quote) fputc('"', file);
    for (p = value; *p; p++) { if (*p == '"') fputc('"', file); fputc(*p, file); }
    if (quote) fputc('"', file);
}
