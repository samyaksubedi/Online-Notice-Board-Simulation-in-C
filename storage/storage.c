/*
 * storage.c
 * ---------
 * Creates the data files and reads/writes CSV text safely.
 */

#include "storage.h"

#include <direct.h> /* _mkdir(): creates a folder (Windows-specific header) */
#include <errno.h>  /* errno / EEXIST: error codes set by system functions */
#include <stdio.h>  /* FILE, fopen(), fputs(), fclose(), perror() */
#include <string.h> /* strpbrk() */

/*
 * Makes sure the file at "path" exists. If it does not, creates it and
 * writes the "header" (the first line with the column names).
 * Returns 1 if the file exists or was created, 0 on error.
 */
static int ensure_file(const char *path, const char *header) {
    /* fopen opens a file. "r" = read mode. It returns NULL if the file does not exist.
       FILE * is a pointer to an object that C uses to keep track of an open file. */
    FILE *file = fopen(path, "r");
    if (file) {
        fclose(file);
        return 1;
    } /* already exists: close it and we're done */

    /* "w" = write mode: creates a new, empty file. */
    file = fopen(path, "w");
    if (!file) {
        perror(path);
        return 0;
    } /* perror prints the reason it failed */

    fputs(header, file); /* write the column names as the first line */
    fclose(file);        /* always close files you opened */
    return 1;
}

int initialize_storage(void) {
    /* Create the "data" folder. _mkdir returns 0 on success.
       If it fails because the folder ALREADY EXISTS (errno == EEXIST), that's fine.
       Any other failure is a real problem. */
    if (_mkdir("data") != 0 && errno != EEXIST) {
        perror("data");
        return 0;
    }

    /* Both files must be ready. "&&" means the second call only runs if the first succeeded. */
    return ensure_file(USERS_FILE, "id,email,password,role,first_login\n") &&
           ensure_file(NOTICES_FILE, "id,title,description,created_at,updated_at\n");
}

/*
 * Splits one CSV line into fields.
 * Normal values are separated by commas:   1,Holiday,Closed on Friday
 * Values that contain commas are wrapped in double quotes:
 *     2,Notice,"Bring pens, paper and ID"
 * and a quote inside a quoted value is written twice:  "He said ""hi"""
 */
int csv_parse_line(const char *line, char fields[][MAX_CSV_FIELD], int max_fields) {
    int count = 0;        /* how many fields we have finished */
    int quoted = 0;       /* 1 while we are inside "double quotes" */
    size_t pos = 0;       /* where the next character goes inside the current field */
    const char *p = line; /* p walks through the line one character at a time */

    /* Keep going while there is text left (*p is not '\0') and room for more fields. */
    while (*p && count < max_fields) {
        pos = 0;
        quoted = 0;

        /* A field that starts with " is a quoted field. Skip the opening quote. */
        if (*p == '"') {
            quoted = 1;
            p++;
        }

        /* Copy characters into the current field until the field ends. */
        while (*p) {
            if (quoted && *p == '"' && p[1] == '"') {
                /* Two quotes "" inside a quoted field mean one real " character.
                   "pos + 1 < MAX_CSV_FIELD" makes sure we never write past the end. */
                if (pos + 1 < MAX_CSV_FIELD)
                    fields[count][pos++] = '"';
                p += 2; /* skip both quote characters */
            } else if (quoted && *p == '"') {
                /* A single quote closes the quoted field. */
                p++;
                quoted = 0;
                break;
            } else if (!quoted && (*p == ',' || *p == '\n' || *p == '\r')) {
                /* Outside quotes, a comma or the end of the line ends the field.
                   ('\r' is part of the Windows line ending "\r\n".) */
                break;
            } else {
                /* A normal character: copy it. "pos++" uses pos, THEN adds 1 to it. */
                if (pos + 1 < MAX_CSV_FIELD)
                    fields[count][pos++] = *p;
                p++;
            }
        }

        /* If we are still "inside quotes" here, the closing quote was missing: broken line. */
        if (quoted)
            return -1;

        fields[count][pos] = '\0'; /* end the field's text */
        count++;

        if (*p == ',')
            p++; /* a comma means another field follows */
        else {
            /* Otherwise we should be at the end of the line. Skip "\r\n".
               If anything else is still left, the line is broken. */
            while (*p == '\n' || *p == '\r')
                p++;
            if (*p)
                return -1;
            break;
        }
    }
    return count;
}

void csv_write_field(FILE *file, const char *value) {
    const char *p;

    /* strpbrk searches "value" for ANY of the listed characters.
       If one is found, the value must be wrapped in quotes.
       "!= NULL" turns the result into 1 (found) or 0 (not found). */
    int quote = strpbrk(value, ",\"\n\r") != NULL;

    if (quote)
        fputc('"', file); /* opening quote */

    /* Write each character. A " inside the value is written twice (""). */
    for (p = value; *p; p++) {
        if (*p == '"')
            fputc('"', file);
        fputc(*p, file);
    }

    if (quote)
        fputc('"', file); /* closing quote */
}
