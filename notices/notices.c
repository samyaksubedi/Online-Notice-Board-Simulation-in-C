/*
 * notices.c
 * ---------
 * Everything to do with notices: reading them from data/notices.csv,
 * saving them back, creating, editing, deleting, printing and sorting.
 *
 * Same idea as users.c: load all notices into an array, change the array,
 * then save the whole array back to the file.
 */

#include "notices.h"

#include "../storage/storage.h" /* NOTICES_FILE, MAX_NOTICES, CSV helpers */
#include "../utils/utils.h"     /* is_blank(), current_timestamp(), parse_timestamp() */
#include <stdio.h>              /* file and terminal input/output */
#include <stdlib.h>             /* qsort(): the built-in sorting function */
#include <string.h>             /* strcpy(), strncpy(), strcmp() */

int load_notices(Notice notices[], int capacity, int *count) {
    FILE *f = fopen(NOTICES_FILE, "r");
    char line[2300];          /* one line of the file (a notice can be long) */
    char x[5][MAX_CSV_FIELD]; /* the 5 values: id, title, description, created_at, updated_at */
    int n = 0, g, id;         /* n = notices stored, g = values found on the line */

    *count = 0;
    if (!f)
        return 0;
    fgets(line, sizeof(line), f); /* skip the header line */

    while (fgets(line, sizeof(line), f)) {
        g = csv_parse_line(line, x, 5);

        /* Skip broken lines, a full array, a non-numeric id, or a duplicate id. */
        if (g != 5 || n >= capacity || sscanf(x[0], "%d", &id) != 1 || find_notice_by_id(notices, n, id) >= 0)
            continue;

        /* Copy each value safely (see users.c for why strncpy + '\0' is used). */
        notices[n].id = id;
        strncpy(notices[n].title, x[1], TITLE_LEN - 1);
        notices[n].title[TITLE_LEN - 1] = 0;
        strncpy(notices[n].description, x[2], DESCRIPTION_LEN - 1);
        notices[n].description[DESCRIPTION_LEN - 1] = 0;
        strncpy(notices[n].created_at, x[3], TIMESTAMP_LEN - 1);
        notices[n].created_at[TIMESTAMP_LEN - 1] = 0;
        strncpy(notices[n].updated_at, x[4], TIMESTAMP_LEN - 1);
        notices[n].updated_at[TIMESTAMP_LEN - 1] = 0;
        n++;
    }
    fclose(f);
    *count = n;
    return 1;
}

int save_notices(const Notice n[], int count) {
    /* Same safe-saving steps as save_users(): write to a .tmp file, keep a .bak
       backup while swapping, then delete the backup. */
    FILE *f = fopen("data/notices.tmp", "w");
    int i;
    if (!f)
        return 0;

    fputs("id,title,description,created_at,updated_at\n", f);
    for (i = 0; i < count; i++) {
        fprintf(f, "%d,", n[i].id);
        csv_write_field(f, n[i].title); /* titles/descriptions may contain commas, so use the CSV helper */
        fputc(',', f);
        csv_write_field(f, n[i].description);
        fprintf(f, ",%s,%s\n", n[i].created_at, n[i].updated_at); /* time stamps never contain commas */
    }

    if (fclose(f) != 0) {
        remove("data/notices.tmp");
        return 0;
    }
    remove("data/notices.bak");
    if (rename(NOTICES_FILE, "data/notices.bak") != 0) {
        remove("data/notices.tmp");
        return 0;
    }
    if (rename("data/notices.tmp", NOTICES_FILE) != 0) {
        rename("data/notices.bak", NOTICES_FILE);
        return 0;
    }
    remove("data/notices.bak");
    return 1;
}

int find_notice_by_id(const Notice n[], int count, int id) {
    int i;
    for (i = 0; i < count; i++)
        if (n[i].id == id)
            return i; /* found: return its position in the array */
    return -1;        /* not found */
}

/* Reports 1 if notices.csv has any broken, empty or duplicate lines. */
int notices_data_has_integrity_issues(void) {
    FILE *f = fopen(NOTICES_FILE, "r");
    char line[2300], x[5][MAX_CSV_FIELD];
    Notice accepted[MAX_NOTICES]; /* notices that passed, used to spot duplicate ids */
    int n = 0, g, id, bad = 0;

    if (!f)
        return 0;
    fgets(line, sizeof(line), f); /* skip the header */

    while (fgets(line, sizeof(line), f)) {
        g = csv_parse_line(line, x, 5);
        if (g != 5 || n >= MAX_NOTICES || sscanf(x[0], "%d", &id) != 1 || id <= 0 || is_blank(x[1]) || is_blank(x[2]) ||
            find_notice_by_id(accepted, n, id) >= 0) {
            bad = 1;
            continue;
        }
        accepted[n].id = id;
        n++;
    }
    fclose(f);
    return bad;
}

int create_notice(const char *t, const char *d) {
    Notice n[MAX_NOTICES];
    int c, i, max = 0; /* c = how many notices exist, max = biggest id */

    /* Title and description are required, the file must load, and there must be room. */
    if (!t || !d || is_blank(t) || is_blank(d) || !load_notices(n, MAX_NOTICES, &c) || c >= MAX_NOTICES)
        return 0;

    for (i = 0; i < c; i++)
        if (n[i].id > max)
            max = n[i].id;

    /* Fill in the new notice at the end of the array. */
    n[c].id = max + 1;
    strcpy(n[c].title, t);
    strcpy(n[c].description, d);
    current_timestamp(n[c].created_at);       /* "now" */
    strcpy(n[c].updated_at, n[c].created_at); /* a new notice has not been edited yet */

    return save_notices(n, c + 1);
}

int update_notice(int id, const char *t, const char *d) {
    Notice n[MAX_NOTICES];
    int c, x; /* x = position of the notice we are editing */

    if (!load_notices(n, MAX_NOTICES, &c))
        return 0;
    x = find_notice_by_id(n, c, id);
    if (x < 0)
        return 0;

    /* Only replace a value if a new, non-blank one was given. */
    if (t && !is_blank(t))
        strcpy(n[x].title, t);
    if (d && !is_blank(d))
        strcpy(n[x].description, d);
    current_timestamp(n[x].updated_at); /* remember when it was edited */

    return save_notices(n, c);
}

int delete_notice(int id) {
    Notice n[MAX_NOTICES];
    int c, x, i;

    if (!load_notices(n, MAX_NOTICES, &c))
        return 0;
    x = find_notice_by_id(n, c, id);
    if (x < 0)
        return 0;

    /* Shift every later notice one place to the left, overwriting the deleted one. */
    for (i = x; i < c - 1; i++)
        n[i] = n[i + 1];

    return save_notices(n, c - 1);
}

/* "const Notice *n" = a pointer to a notice we only read. "n->id" reads a field through the pointer. */
void display_notice(const Notice *n) {
    puts("----------------------------------------");
    printf("ID: %d\nTitle: %s\nDescription: %s\nCreated: %s\nLast updated: %s\n", n->id, n->title, n->description,
           n->created_at, n->updated_at);
}

void display_all_notices(void) {
    Notice n[MAX_NOTICES];
    int c, i;
    if (!load_notices(n, MAX_NOTICES, &c)) {
        puts("Unable to read notices.");
        return;
    }
    if (!c) {
        puts("No notices available.");
        return;
    } /* "!c" is true when c == 0 */
    for (i = 0; i < c; i++)
        display_notice(&n[i]); /* "&n[i]" = the address of the i-th notice */
}

void display_notice_by_id(int id) {
    Notice n[MAX_NOTICES];
    int c, x;
    if (!load_notices(n, MAX_NOTICES, &c)) {
        puts("Unable to read notices.");
        return;
    }
    x = find_notice_by_id(n, c, id);
    if (x < 0)
        puts("Notice not found.");
    else
        display_notice(&n[x]);
}

/*
 * Compares two time stamps.
 * Returns a negative number if left is earlier, 0 if equal, positive if left is later.
 */
static int compare_time(const char *left, const char *right) {
    struct tm a, b; /* broken-down dates */
    time_t ta, tb;  /* dates as "seconds since 1970", easy to compare */

    /* If a time stamp cannot be read, fall back to comparing the text itself. */
    if (!parse_timestamp(left, &a) || !parse_timestamp(right, &b))
        return strcmp(left, right);

    ta = mktime(&a);
    tb = mktime(&b);
    /* Each comparison gives 1 or 0, so this returns 1 (later), -1 (earlier) or 0 (same). */
    return (ta > tb) - (ta < tb);
}

/*
 * qsort() needs a "comparison function" that tells it which of two items comes first.
 * qsort passes us "const void *" pointers: "void *" means "a pointer to anything".
 * We cast them back to "const Notice *" so we can read the date fields.
 */
static int cmp_created(const void *a, const void *b) {
    return compare_time(((const Notice *)a)->created_at, ((const Notice *)b)->created_at);
}
static int cmp_updated(const void *a, const void *b) {
    return compare_time(((const Notice *)a)->updated_at, ((const Notice *)b)->updated_at);
}

void display_sorted_notices(int criterion, int ascending) {
    Notice n[MAX_NOTICES];
    int c, i;

    if (!load_notices(n, MAX_NOTICES, &c)) {
        puts("Unable to read notices.");
        return;
    }
    if (!c) {
        puts("No notices available.");
        return;
    }

    /* qsort(array, number of items, size of one item, comparison function).
       The ternary "?:" picks which comparison function to pass in.
       Passing a function's name WITHOUT () hands over the function itself
       (a "function pointer"), so qsort can call it whenever it needs to. */
    qsort(n, c, sizeof(Notice), criterion == SORT_CREATED ? cmp_created : cmp_updated);

    /* The array is now oldest -> newest.
       Ascending: walk forwards (0, 1, 2, ...). Descending: walk backwards (c-1, ..., 0).
       Each part of this for-loop uses a ternary to choose the direction. */
    for (i = ascending ? 0 : c - 1; ascending ? i < c : i >= 0; ascending ? i++ : i--)
        display_notice(&n[i]);
}
