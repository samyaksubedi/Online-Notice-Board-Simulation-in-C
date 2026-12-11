/*
 * utils.c
 * -------
 * Small helper functions used everywhere in the program:
 * reading keyboard input, checking text, and working with dates.
 */

#include "utils.h" /* our own declarations for the functions below */

#include <ctype.h>  /* isspace(), tolower(): functions that check/convert single characters */
#include <stdio.h>  /* printf(), puts(), fgets(), getchar(): input and output */
#include <stdlib.h> /* strtol(): converts text to a number */
#include <string.h> /* strlen(), strchr(), strcpy(): working with text */
#include <time.h>   /* time(), localtime(), strftime(), mktime(): dates and times */

/*
 * Throws away any characters the user typed that did not fit into our buffer,
 * up to and including the Enter key ('\n').
 * Without this, the leftover characters would be read by the NEXT question.
 *
 * "static" in front of a function means it can only be used inside this file.
 */
static void discard_remainder(void) {
    int c; /* getchar() returns an int (not char) so it can also return EOF */
    /* Keep reading one character at a time until we reach the end of the line
       ('\n') or the end of input (EOF = "End Of File"). The loop body { } is
       empty on purpose: reading the character is all we want to do. */
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int read_line(const char *prompt, char *buffer, size_t size) {
    size_t length;

    /* Show the question only if one was given (NULL means "no prompt"). */
    if (prompt)
        printf("%s", prompt);

    /* fgets reads at most size-1 characters from the keyboard (stdin) into buffer
       and always ends it with '\0'. It returns NULL if there is no more input.
       "(int)size" is a CAST: it converts size from size_t to int, because
       fgets expects an int. */
    if (!fgets(buffer, (int)size, stdin))
        return 0;

    length = strlen(buffer); /* number of characters before the '\0' */

    /* fgets keeps the Enter key ('\n') at the end. Remove it by replacing it
       with '\0' (the end-of-text marker). If there is no '\n', the line was too
       long for the buffer, so throw away the rest of it. */
    if (length > 0 && buffer[length - 1] == '\n')
        buffer[length - 1] = '\0';
    else
        discard_remainder();

    return 1;
}

int is_blank(const char *text) {
    /* "*text" is the character the pointer currently points at.
       The loop runs until we reach '\0' (which counts as false). */
    while (*text) {
        /* isspace() is true for spaces, tabs and new lines.
           "(unsigned char)" is a cast that keeps isspace() safe for all characters. */
        if (!isspace((unsigned char)*text))
            return 0; /* found a real character */
        text++;       /* move the pointer to the next character */
    }
    return 1; /* only spaces (or nothing at all) were found */
}

int read_required_line(const char *prompt, char *buffer, size_t size) {
    /* A do-while loop runs its body at least once, then repeats while the
       condition at the bottom is true. */
    do {
        if (!read_line(prompt, buffer, size))
            return 0; /* input ended */
        if (is_blank(buffer))
            puts("This field cannot be empty.");
    } while (is_blank(buffer));
    return 1;
}

int read_int(const char *prompt, int *value) {
    char line[64]; /* the typed text */
    char *end;     /* strtol will point this at the first character it could NOT convert */
    long parsed;   /* "long" is a whole-number type that can hold bigger values than int */

    /* Read the line; an empty line is not a valid number. */
    if (!read_line(prompt, line, sizeof(line)) || is_blank(line))
        return 0;

    /* strtol = "string to long". Converts "42" to 42.
       The last argument 10 means "base 10" (normal decimal numbers).
       "&end" passes the ADDRESS of end, so strtol can change it. */
    parsed = strtol(line, &end, 10);

    /* Skip any spaces after the number. */
    while (isspace((unsigned char)*end))
        end++;

    /* If anything else is left (like "12abc"), or the number is negative or too
       big to fit in an int, it is not valid. 2147483647 is the largest int value. */
    if (*end || parsed < 0 || parsed > 2147483647L)
        return 0;

    /* "*value = ..." stores the result in the caller's variable (through the pointer). */
    *value = (int)parsed;
    return 1;
}

int confirm_action(const char *prompt) {
    char answer[16];
    if (!read_line(prompt, answer, sizeof(answer)))
        return 0;
    /* Only "y..." or "Y..." counts as yes. Anything else (including Enter) means no. */
    return answer[0] == 'y' || answer[0] == 'Y';
}

int is_valid_email(const char *email) {
    /* strchr finds the first '@' and returns a pointer to it, or NULL if there is none. */
    const char *at = strchr(email, '@');

    /* All of these must be true for the email to be accepted:
       - at:                          there is an '@'
       - at != email:                 the '@' is not the very first character
       - at[1]:                       there is at least one character after '@'
       - strchr(at + 1, '.') != NULL: there is a '.' somewhere after the '@'
       - !strchr(email, ' '):         there are no spaces anywhere */
    return at && at != email && at[1] && strchr(at + 1, '.') != NULL && !strchr(email, ' ');
}

void lowercase(char *text) {
    /* A for-loop with an empty first part: the pointer "text" already starts at
       the first character. Each step moves to the next character until '\0'. */
    for (; *text; text++)
        *text = (char)tolower((unsigned char)*text); /* replace with its lower-case version */
}

void current_timestamp(char output[20]) {
    time_t now = time(NULL);            /* seconds since 1 Jan 1970 (the current time) */
    struct tm *local = localtime(&now); /* split into year, month, day, hour... in local time */

    /* strftime = "string format time": writes the date as text.
       %Y = year, %m = month, %d = day, %H = hour, %M = minute, %S = second. */
    if (local)
        strftime(output, 20, "%Y-%m-%d %H:%M:%S", local);
    else
        strcpy(output, "1970-01-01 00:00:00"); /* fallback if localtime failed */
}

int parse_timestamp(const char *text, struct tm *out) {
    int y, mo, d, h, mi, s;

    /* memset fills the whole struct with zeros so no field is left with garbage. */
    memset(out, 0, sizeof(*out));

    /* sscanf reads numbers out of a string using a pattern.
       It returns how many values it managed to read; we need all 6. */
    if (sscanf(text, "%d-%d-%d %d:%d:%d", &y, &mo, &d, &h, &mi, &s) != 6)
        return 0;

    /* struct tm counts years from 1900 and months from 0 (January = 0),
       so we adjust the numbers. "out->tm_year" is the same as "(*out).tm_year":
       the arrow -> reaches a struct field through a pointer. */
    out->tm_year = y - 1900;
    out->tm_mon = mo - 1;
    out->tm_mday = d;
    out->tm_hour = h;
    out->tm_min = mi;
    out->tm_sec = s;
    out->tm_isdst = -1; /* -1 = "let the computer work out daylight saving time" */

    /* mktime turns the struct into a time value; it returns -1 if the date is impossible.
       "(time_t)-1" casts -1 to the time_t type so the comparison is correct. */
    return mktime(out) != (time_t)-1;
}

void print_header(const char *title) {
    puts("========================================");
    printf("%s\n", title); /* %s is replaced by the text in "title" */
    puts("========================================");
}
