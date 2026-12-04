#ifndef USERS_H
#define USERS_H

#include "../models/user.h"

int load_users(User users[], int capacity, int *count);
int save_users(const User users[], int count);
int admin_exists(void);
int count_admins(void);
int is_primary_admin_id(int id);
int users_data_has_integrity_issues(void);
int find_user_by_email(const User users[], int count, const char *email);
int find_user_by_id(const User users[], int count, int id);
int create_user(const char *email, const char *password, const char *role);
int delete_student(int id);
int update_user_password(int id, const char *password);
void display_students(void);
void display_student_by_id(int id);

#endif
