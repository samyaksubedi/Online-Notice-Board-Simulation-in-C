/*
 * notice.h
 * --------
 * Describes what a "Notice" (one announcement on the board) looks like.
 */

/* Include guard: stops this file from being read twice (see user.h for details). */
#ifndef NOTICE_H
#define NOTICE_H

/* Maximum sizes for each piece of text. They include room for the ending '\0'. */
#define TITLE_LEN       200
#define DESCRIPTION_LEN 1000
#define TIMESTAMP_LEN   20 /* "YYYY-MM-DD HH:MM:SS" is 19 characters + 1 for '\0' */

/*
 * A Notice groups all information about one announcement.
 * "typedef" lets us write "Notice n;" instead of "struct ... n;".
 */
typedef struct {
    int id;                            /* unique number of the notice */
    char title[TITLE_LEN];             /* short heading, e.g. "Holiday Notice" */
    char description[DESCRIPTION_LEN]; /* the full message */
    char created_at[TIMESTAMP_LEN];    /* date and time the notice was first made */
    char updated_at[TIMESTAMP_LEN];    /* date and time it was last edited */
} Notice;

#endif /* NOTICE_H */
