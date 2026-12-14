/*
 * admin.c
 * -------
 * The admin's menus in the terminal version:
 * managing notices, managing students, viewing/sorting notices, changing password.
 */

#include "admin.h"
#include "../auth/auth.h"       /* change_own_password() */
#include "../notices/notices.h" /* create_notice(), display_all_notices(), ... */
#include "../users/users.h"     /* create_user(), display_students(), delete_student() */
#include "../utils/utils.h"     /* read_int(), read_line(), confirm_action(), ... */
#include <stdio.h>
#include <string.h>

/* The "Notice Management" sub-menu. Loops until the admin picks "Back". */
static void manage_notices(void) {
    int ch, id;   /* ch = menu choice, id = notice id typed by the admin */
    char t[200];  /* title */
    char d[1000]; /* description */

    /* "for (;;)" is a loop with no condition: it repeats forever
       until a "return" (or "break" out of the loop) happens. */
    for (;;) {
        print_header("NOTICE MANAGEMENT");
        puts(
            "1. Create Notice\n2. View All Notices\n3. View Notice by ID\n4. Update Notice\n5. Delete Notice\n6. Back");

        if (!read_int("Select an option: ", &ch)) {
            puts("Invalid selection.");
            continue; /* "continue" jumps straight to the next round of the loop */
        }
        if (ch == 6)
            return; /* Back: leave this menu */

        /* A switch picks the "case" whose number matches ch.
           "break" ends the switch; without it the code would fall into the next case. */
        switch (ch) {
            case 1:
                /* Both fields are required. The "?:" picks which message to print. */
                if (read_required_line("Title: ", t, sizeof(t)) && read_required_line("Description: ", d, sizeof(d)))
                    puts(create_notice(t, d) ? "Notice created." : "Could not create notice.");
                break;
            case 2:
                display_all_notices();
                break;
            case 3:
                if (read_int("Notice ID: ", &id))
                    display_notice_by_id(id);
                else
                    puts("Invalid ID.");
                break;
            case 4:
                if (!read_int("Notice ID: ", &id)) {
                    puts("Invalid ID.");
                    break;
                }
                display_notice_by_id(id); /* show the current text first */
                /* read_line (not read_required_line) so the admin may press Enter to keep the old value. */
                if (read_line("New title (blank keeps current): ", t, sizeof(t)) &&
                    read_line("New description (blank keeps current): ", d, sizeof(d)))
                    puts(update_notice(id, t, d) ? "Notice updated." : "Notice not found or could not update.");
                break;
            case 5:
                /* Ask for confirmation before deleting anything. */
                if (read_int("Notice ID: ", &id) && confirm_action("Delete this notice? (y/N): "))
                    puts(delete_notice(id) ? "Notice deleted." : "Notice not found or could not delete.");
                else
                    puts("Deletion cancelled or invalid ID.");
                break;
            default: /* "default" runs when no case matched */
                puts("Invalid selection.");
        }
    }
}

/* The "Student Management" sub-menu. Loops until the admin picks "Back". */
static void manage_students(void) {
    int ch, id;
    char email[EMAIL_LEN], pass[PASSWORD_LEN], confirm[PASSWORD_LEN];

    for (;;) {
        print_header("STUDENT MANAGEMENT");
        puts("1. Add Student\n2. View All Students\n3. View Student by ID\n4. Delete Student\n5. Back");

        if (!read_int("Select an option: ", &ch)) {
            puts("Invalid selection.");
            continue;
        }
        if (ch == 5)
            return;

        switch (ch) {
            case 1:
                if (!read_required_line("Student email: ", email, sizeof(email)))
                    break;
                lowercase(email);
                if (!is_valid_email(email)) {
                    puts("Invalid email.");
                    break;
                }
                if (!read_required_line("Password: ", pass, sizeof(pass)) ||
                    !read_required_line("Confirm password: ", confirm, sizeof(confirm)))
                    break;
                if (strcmp(pass, confirm)) {
                    puts("Passwords do not match.");
                    break;
                }
                /* The new student will have first_login = 1 and must change this password when they log in. */
                puts(create_user(email, pass, "student") ? "Student created."
                                                         : "Could not create student. Email may already exist.");
                break;
            case 2:
                display_students();
                break;
            case 3:
                if (read_int("Student ID: ", &id))
                    display_student_by_id(id);
                else
                    puts("Invalid ID.");
                break;
            case 4:
                if (read_int("Student ID: ", &id) && confirm_action("Delete this student? (y/N): "))
                    puts(delete_student(id) ? "Student deleted." : "Student not found or cannot be deleted.");
                else
                    puts("Deletion cancelled or invalid ID.");
                break;
            default:
                puts("Invalid selection.");
        }
    }
}

/* Asks how to sort, then prints the notices in that order. */
static void sort_menu(void) {
    int by, order;

    puts("1. Sort by Created Date\n2. Sort by Updated Date\n3. Back");
    if (!read_int("Select an option: ", &by) || by == 3)
        return;
    if (by < 1 || by > 2) {
        puts("Invalid selection.");
        return;
    }

    puts("1. Ascending (Oldest First)\n2. Descending (Newest First)");
    if (!read_int("Select sorting order: ", &order) || order < 1 || order > 2) {
        puts("Invalid selection.");
        return;
    }

    /* "order == 1" is 1 (true) for ascending and 0 (false) for descending. */
    display_sorted_notices(by, order == 1);
}

void run_admin_dashboard(User *admin) {
    int ch;
    for (;;) {
        print_header("ADMIN DASHBOARD");
        puts("1. Manage Notices\n2. Manage Students\n3. View Notices\n4. Sort Notices\n5. Change Password\n6. Logout");

        if (!read_int("Select an option: ", &ch)) {
            puts("Invalid selection.");
            continue;
        }
        switch (ch) {
            case 1:
                manage_notices();
                break;
            case 2:
                manage_students();
                break;
            case 3:
                display_all_notices();
                break;
            case 4:
                sort_menu();
                break;
            case 5:
                change_own_password(admin); /* "admin" is already a pointer, so no & is needed */
                break;
            case 6:
                return; /* Logout: go back to the main menu in terminal.c */
            default:
                puts("Invalid selection.");
        }
    }
}
