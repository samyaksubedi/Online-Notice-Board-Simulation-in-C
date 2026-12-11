#include "auth.h"
#include "../storage/storage.h"
#include "../users/users.h"
#include "../utils/utils.h"
#include <stdio.h>
#include <string.h>

int create_initial_admin(void)
{
    char email[EMAIL_LEN], pass[PASSWORD_LEN], confirm[PASSWORD_LEN];
    print_header("WELCOME - CREATE INITIAL ADMIN");
    do
    {
        if (!read_required_line("Admin email: ", email, sizeof(email)))
            return 0;
        lowercase(email);
        if (!is_valid_email(email))
            puts("Enter a valid email address.");
    } while (!is_valid_email(email));
    if (!read_required_line("Admin password: ", pass, sizeof(pass)))
        return 0;
    if (!read_required_line("Confirm password: ", confirm, sizeof(confirm)))
        return 0;
    if (strcmp(pass, confirm))
    {
        puts("Passwords do not match.");
        return 0;
    }
    if (!create_user(email, pass, "admin"))
    {
        puts("Could not create admin account.");
        return 0;
    }
    puts("Admin account created. Please log in.");
    return 1;
}
int login(User *user)
{
    User users[MAX_USERS];
    int count, index;
    char email[EMAIL_LEN], pass[PASSWORD_LEN];
    if (!read_required_line("Email: ", email, sizeof(email)) || !read_required_line("Password: ", pass, sizeof(pass)))
        return 0;
    lowercase(email);
    if (!load_users(users, MAX_USERS, &count))
    {
        puts("Unable to read user data.");
        return 0;
    }
    index = find_user_by_email(users, count, email);
    if (index < 0 || strcmp(users[index].password, pass))
    {
        puts("Invalid email or password.");
        return 0;
    }
    if (!strcmp(users[index].role, "admin") && !is_primary_admin_id(users[index].id))
    {
        puts("Duplicate administrator record is blocked. Keep only one admin account.");
        return 0;
    }
    *user = users[index];
    return 1;
}
void change_own_password(User *user)
{
    char old[PASSWORD_LEN], newp[PASSWORD_LEN], confirm[PASSWORD_LEN];
    if (!read_required_line("Current password: ", old, sizeof(old)))
        return;
    if (strcmp(old, user->password))
    {
        puts("Current password is incorrect.");
        return;
    }
    if (!read_required_line("New password: ", newp, sizeof(newp)) || !read_required_line("Confirm new password: ", confirm, sizeof(confirm)))
        return;
    if (strcmp(newp, confirm))
    {
        puts("Passwords do not match.");
        return;
    }
    if (strlen(newp) < 6)
    {
        puts("New password must contain at least 6 characters.");
        return;
    }
    if (!strcmp(newp, user->password))
    {
        puts("New password must be different from the current password.");
        return;
    }
    if (update_user_password(user->id, newp))
    {
        strcpy(user->password, newp);
        user->first_login = 0;
        puts("Password changed successfully.");
    }
    else
        puts("Could not update password.");
}
