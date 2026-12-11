/*
 * utils.h
 * -------
 * "utils" = utilities: small general-purpose helper functions used all over
 * the program (reading keyboard input, checking emails, dates, ...).
 * The code for these functions is in utils.c.
 */

/* Include guard: prevents this file from being processed twice. */
#ifndef UTILS_H
#define UTILS_H

#include <stddef.h> /* defines size_t: an unsigned (never negative) whole-number type used for sizes */
#include <time.h>   /* defines struct tm: a struct holding year, month, day, hour, ... */

/* Prints "prompt", then reads one line typed by the user into buffer.
   "size" is how big buffer is, so we never write past its end.
   Returns 1 on success, 0 if input ended (e.g. Ctrl+Z). */
int read_line(const char *prompt, char *buffer, size_t size);

/* Same as read_line, but keeps asking until the user types something that is not empty. */
int read_required_line(const char *prompt, char *buffer, size_t size);

/* Reads a whole number (like 3 or 42) into *value. Returns 0 if the input was not a valid number. */
int read_int(const char *prompt, int *value);

/* Asks a yes/no question. Returns 1 only if the answer starts with 'y' or 'Y'. */
int confirm_action(const char *prompt);

/* Simple email check: must contain '@', something before it, and a '.' after it. */
int is_valid_email(const char *email);

/* Returns 1 if the text is empty or contains only spaces/tabs/new lines. */
int is_blank(const char *text);

/* Changes every letter in text to lower case, e.g. "ABC@X.COM" -> "abc@x.com". */
void lowercase(char *text);

/* Writes the current date and time into output as "YYYY-MM-DD HH:MM:SS".
   output must have room for 20 characters. */
void current_timestamp(char output[20]);

/* Turns text like "2026-12-07 09:27:29" into a struct tm. Returns 1 on success. */
int parse_timestamp(const char *text, struct tm *out);

/* Prints a title between two lines of '=' characters. */
void print_header(const char *title);

#endif /* UTILS_H */
