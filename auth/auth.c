/*
 * auth.c
 * ------
 * Terminal version of: creating the first admin, logging in,
 * and changing your own password.
 */

#include "auth.h"
#include "../storage/storage.h" /* MAX_USERS */
#include "../users/users.h"     /* load_users(), create_user(), update_user_password(), ... */
#include "../utils/utils.h"     /* read_required_line(), lowercase(), print_header(), ... */
#include <stdio.h>              /* puts() */
#include <string.h>             /* strcmp(), strcpy(), strlen() */

int create_initial_admin(void) {
    /* Three text boxes ("buffers") for what the user types. */
    char email[EMAIL_LEN], pass[PASSWORD_LEN], confirm[PASSWORD_LEN];

    print_header("WELCOME - CREATE INITIAL ADMIN");

    /* Keep asking for the email until a valid one is typed.
       do { ... } while (...) always runs the body at least once. */
    do {
        /* sizeof(email) tells read_required_line how big the buffer is. */
        if (!read_required_line("Admin email: ", email, sizeof(email)))
            return 0; /* input ended: give up */
        lowercase(email);
        if (!is_valid_email(email))
            puts("Enter a valid email address.");
    } while (!is_valid_email(email));

    if (!read_required_line("Admin password: ", pass, sizeof(pass)))
        return 0;
    if (!read_required_line("Confirm password: ", confirm, sizeof(confirm)))
        return 0;

    /* strcmp returns 0 if the strings are equal, anything else if they differ. */
    if (strcmp(pass, confirm)) {
        puts("Passwords do not match.");
        return 0;
    }

    /* create_user also checks the password length and saves the account. */
    if (!create_user(email, pass, "admin")) {
        puts("Could not create admin account.");
        return 0;
    }
    puts("Admin account created. Please log in.");
    return 1;
}

int login(User *user) {
    User users[MAX_USERS]; /* every account, loaded from the file */
    int count, index;
    char email[EMAIL_LEN], pass[PASSWORD_LEN];

    /* "||" stops early: if reading the email fails, the password is not asked. */
    if (!read_required_line("Email: ", email, sizeof(email)) || !read_required_line("Password: ", pass, sizeof(pass)))
        return 0;
    lowercase(email); /* so "Admin@X.com" and "admin@x.com" are treated the same */

    /* "&count" passes the address of count, so load_users can store the number of users in it. */
    if (!load_users(users, MAX_USERS, &count)) {
        puts("Unable to read user data.");
        return 0;
    }

    index = find_user_by_email(users, count, email);

    /* Wrong if the email was not found (-1) OR the password does not match.
       We show the same message for both, so nobody can guess which emails exist. */
    if (index < 0 || strcmp(users[index].password, pass)) {
        puts("Invalid email or password.");
        return 0;
    }

    /* Safety check: only the main admin account may log in as admin. */
    if (!strcmp(users[index].role, "admin") && !is_primary_admin_id(users[index].id)) {
        puts("Duplicate administrator record is blocked. Keep only one admin account.");
        return 0;
    }

    /* "*user = users[index];" copies the whole found User into the caller's variable.
       The * means "the variable this pointer points to". */
    *user = users[index];
    return 1;
}

void change_own_password(User *user) {
    char old[PASSWORD_LEN], newp[PASSWORD_LEN], confirm[PASSWORD_LEN];

    /* "return;" in a void function simply leaves the function early. */
    if (!read_required_line("Current password: ", old, sizeof(old)))
        return;

    /* "user->password" reads the password field through the pointer
       (it means the same as "(*user).password"). */
    if (strcmp(old, user->password)) {
        puts("Current password is incorrect.");
        return;
    }

    if (!read_required_line("New password: ", newp, sizeof(newp)) ||
        !read_required_line("Confirm new password: ", confirm, sizeof(confirm)))
        return;

    if (strcmp(newp, confirm)) {
        puts("Passwords do not match.");
        return;
    }
    if (strlen(newp) < 6) /* strlen = number of characters in the text */
    {
        puts("New password must contain at least 6 characters.");
        return;
    }
    if (!strcmp(newp, user->password)) {
        puts("New password must be different from the current password.");
        return;
    }

    /* Save the new password to the file. */
    if (update_user_password(user->id, newp)) {
        /* Also update the copy in memory, so a second change in the same
           session checks against the NEW password. */
        strcpy(user->password, newp);
        user->first_login = 0;
        puts("Password changed successfully.");
    } else
        puts("Could not update password.");
}
