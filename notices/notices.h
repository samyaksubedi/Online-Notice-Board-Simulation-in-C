#ifndef NOTICES_H
#define NOTICES_H

#include "../models/notice.h"

enum { SORT_CREATED = 1, SORT_UPDATED = 2 };
int load_notices(Notice notices[], int capacity, int *count);
int save_notices(const Notice notices[], int count);
int create_notice(const char *title, const char *description);
int update_notice(int id, const char *title, const char *description);
int delete_notice(int id);
int find_notice_by_id(const Notice notices[], int count, int id);
int notices_data_has_integrity_issues(void);
void display_notice(const Notice *notice);
void display_all_notices(void);
void display_notice_by_id(int id);
void display_sorted_notices(int criterion, int ascending);

#endif
