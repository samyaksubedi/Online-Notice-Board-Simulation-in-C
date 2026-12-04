#include "utils.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void discard_remainder(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

int read_line(const char *prompt, char *buffer, size_t size) {
    size_t length;
    if (prompt) printf("%s", prompt);
    if (!fgets(buffer, (int)size, stdin)) return 0;
    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') buffer[length - 1] = '\0';
    else discard_remainder();
    return 1;
}

int is_blank(const char *text) {
    while (*text) { if (!isspace((unsigned char)*text)) return 0; text++; }
    return 1;
}

int read_required_line(const char *prompt, char *buffer, size_t size) {
    do {
        if (!read_line(prompt, buffer, size)) return 0;
        if (is_blank(buffer)) puts("This field cannot be empty.");
    } while (is_blank(buffer));
    return 1;
}

int read_int(const char *prompt, int *value) {
    char line[64], *end;
    long parsed;
    if (!read_line(prompt, line, sizeof(line)) || is_blank(line)) return 0;
    parsed = strtol(line, &end, 10);
    while (isspace((unsigned char)*end)) end++;
    if (*end || parsed < 0 || parsed > 2147483647L) return 0;
    *value = (int)parsed;
    return 1;
}

int confirm_action(const char *prompt) {
    char answer[16];
    if (!read_line(prompt, answer, sizeof(answer))) return 0;
    return answer[0] == 'y' || answer[0] == 'Y';
}

int is_valid_email(const char *email) {
    const char *at = strchr(email, '@');
    return at && at != email && at[1] && strchr(at + 1, '.') != NULL && !strchr(email, ' ');
}

void lowercase(char *text) { for (; *text; text++) *text = (char)tolower((unsigned char)*text); }

void current_timestamp(char output[20]) {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    if (local) strftime(output, 20, "%Y-%m-%d %H:%M:%S", local);
    else strcpy(output, "1970-01-01 00:00:00");
}

int parse_timestamp(const char *text, struct tm *out) {
    int y, mo, d, h, mi, s;
    memset(out, 0, sizeof(*out));
    if (sscanf(text, "%d-%d-%d %d:%d:%d", &y, &mo, &d, &h, &mi, &s) != 6) return 0;
    out->tm_year = y - 1900; out->tm_mon = mo - 1; out->tm_mday = d;
    out->tm_hour = h; out->tm_min = mi; out->tm_sec = s; out->tm_isdst = -1;
    return mktime(out) != (time_t)-1;
}

void print_header(const char *title) {
    puts("========================================");
    printf("%s\n", title);
    puts("========================================");
}
