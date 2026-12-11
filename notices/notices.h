/*
 * notices.h
 * ---------
 * Declares every function that works with notices:
 * loading, saving, creating, editing, deleting, printing and sorting.
 * The code for these functions is in notices.c.
 */

/* Include guard: prevents this file from being processed twice. */
#ifndef NOTICES_H
#define NOTICES_H

#include "../models/notice.h" /* gives us the Notice type */

/*
 * An "enum" (enumeration) gives names to whole numbers.
 * Here SORT_CREATED means 1 and SORT_UPDATED means 2.
 * Writing SORT_CREATED in the code is clearer than writing a bare 1.
 */
enum { SORT_CREATED = 1, SORT_UPDATED = 2 };

/* Reads every valid notice from notices.csv into notices[].
   The number loaded is written into *count. Returns 1 on success. */
int load_notices(Notice notices[], int capacity, int *count);

/* Writes the whole notices[] array back to notices.csv. Returns 1 on success. */
int save_notices(const Notice notices[], int count);

/* Adds a new notice (time stamps are filled in automatically). Returns 1 on success. */
int create_notice(const char *title, const char *description);

/* Edits a notice. A blank title or description keeps the old value. */
int update_notice(int id, const char *title, const char *description);

/* Removes the notice with this id. Returns 1 on success. */
int delete_notice(int id);

/* Returns the position (index) of the notice with this id, or -1 if not found. */
int find_notice_by_id(const Notice notices[], int count, int id);

/* Returns 1 if notices.csv contains broken or duplicate lines. */
int notices_data_has_integrity_issues(void);

/* Print notices to the terminal. */
void display_notice(const Notice *notice);
void display_all_notices(void);
void display_notice_by_id(int id);

/* Prints notices sorted by created or updated date.
   - criterion: SORT_CREATED or SORT_UPDATED
   - ascending: 1 = oldest first, 0 = newest first */
void display_sorted_notices(int criterion, int ascending);

#endif /* NOTICES_H */
