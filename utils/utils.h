#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>
#include <time.h>

int read_line(const char *prompt, char *buffer, size_t size);
int read_required_line(const char *prompt, char *buffer, size_t size);
int read_int(const char *prompt, int *value);
int confirm_action(const char *prompt);
int is_valid_email(const char *email);
int is_blank(const char *text);
void lowercase(char *text);
void current_timestamp(char output[20]);
int parse_timestamp(const char *text, struct tm *out);
void print_header(const char *title);

#endif
