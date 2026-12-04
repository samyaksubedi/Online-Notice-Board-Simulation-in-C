#ifndef NOTICE_H
#define NOTICE_H

#define TITLE_LEN 200
#define DESCRIPTION_LEN 1000
#define TIMESTAMP_LEN 20

typedef struct
{
    int id;
    char title[TITLE_LEN];
    char description[DESCRIPTION_LEN];
    char created_at[TIMESTAMP_LEN];
    char updated_at[TIMESTAMP_LEN];
} Notice;

#endif
