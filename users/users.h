/*
 * users.h
 * -------
 * Declares every function that works with user accounts:
 * loading, saving, searching, creating, deleting and printing users.
 * The code for these functions is in users.c.
 */

/* Include guard: prevents this file from being processed twice. */
#ifndef USERS_H
#define USERS_H

#include "../models/user.h" /* gives us the User type */

/* Reads every valid user from users.csv into the users[] array.
   - capacity: how many users the array can hold
   - count:    pointer; the function writes the number of users loaded into it
   Returns 1 on success, 0 if the file could not be opened. */
int load_users(User users[], int capacity, int *count);

/* Writes the whole users[] array back to users.csv. Returns 1 on success. */
int save_users(const User users[], int count);

/* Returns 1 (true) if at least one admin account exists, otherwise 0 (false). */
int admin_exists(void);

/* Returns how many admin accounts are stored. */
int count_admins(void);

/* Returns 1 if "id" belongs to the main (lowest-id) admin. */
int is_primary_admin_id(int id);

/* Returns 1 if users.csv contains broken or duplicate lines that were skipped. */
int users_data_has_integrity_issues(void);

/* Searches the array. Returns the POSITION (index) of the matching user,
   or -1 if nobody matches. */
int find_user_by_email(const User users[], int count, const char *email);
int find_user_by_id(const User users[], int count, int id);

/* Adds a new account and saves it. Returns 1 on success, 0 on failure
   (bad email, password too short, email already used, ...). */
int create_user(const char *email, const char *password, const char *role);

/* Deletes the student with this id. Returns 1 on success. */
int delete_student(int id);

/* Changes a user's password and saves it. Returns 1 on success. */
int update_user_password(int id, const char *password);

/* Print students to the terminal. */
void display_students(void);
void display_student_by_id(int id);

#endif /* USERS_H */
