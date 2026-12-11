/*
 * student.c
 * ---------
 * The student's menu in the terminal version:
 * reading notices, sorting them, viewing their profile and changing password.
 */

#include "student.h"
#include "../auth/auth.h"       /* change_own_password() */
#include "../notices/notices.h" /* display_all_notices(), display_notice_by_id(), ... */
#include "../utils/utils.h"     /* read_int(), print_header() */
#include <stdio.h>              /* printf(), puts() */

/* Prints the logged-in student's account details.
   "static" = this helper can only be used inside this file.
   "const User *student" = a pointer to a User that this function will NOT change. */
static void show_profile(const User *student) {
    print_header("MY PROFILE");
    /* "student->id" reads the id field through the pointer. */
    printf("Student ID : %d\n", student->id);
    printf("Email      : %s\n", student->email);
    printf("Role       : %s\n", student->role);
    puts("----------------------------------------");
}

void run_student_dashboard(User *student) {
    int ch;    /* menu choice */
    int id;    /* notice id typed by the student */
    int by;    /* sort by: 1 = created date, 2 = updated date */
    int order; /* 1 = ascending (oldest first), 2 = descending (newest first) */

    /* Repeat the menu forever; option 6 (Logout) leaves with "return". */
    for (;;) {
        print_header("STUDENT DASHBOARD");
        printf("Logged in as: %s\n\n", student->email);
        /* Strings written next to each other ("a" "b") are joined into one string by the compiler. */
        puts("1. View All Notices\n"
             "2. View Notice by ID\n"
             "3. Sort Notices\n"
             "4. View My Profile\n"
             "5. Change Password\n"
             "6. Logout");

        if (!read_int("Select an option: ", &ch)) {
            puts("Invalid selection.");
            continue; /* show the menu again */
        }

        /* Run the code for the chosen option. Each "break" ends the switch. */
        switch (ch) {
            case 1:
                display_all_notices();
                break;
            case 2:
                if (read_int("Notice ID: ", &id))
                    display_notice_by_id(id);
                else
                    puts("Invalid ID.");
                break;
            case 3:
                puts("1. Sort by Created Date\n2. Sort by Updated Date");
                /* "by >= 1 && by <= 2" checks the number is in the allowed range. */
                if (read_int("Select an option: ", &by) && by >= 1 && by <= 2) {
                    puts("1. Ascending\n2. Descending");
                    if (read_int("Select sorting order: ", &order) && order >= 1 && order <= 2)
                        display_sorted_notices(by, order == 1); /* order == 1 -> ascending */
                    else
                        puts("Invalid selection.");
                } else
                    puts("Invalid selection.");
                break;
            case 4:
                show_profile(student);
                break;
            case 5:
                change_own_password(student);
                break;
            case 6:
                return; /* Logout */
            default:
                puts("Invalid selection.");
        }
    }
}
