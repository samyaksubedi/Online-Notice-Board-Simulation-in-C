/*
 * terminal.c
 * ----------
 * Starting point of the TERMINAL (text menu) version of the notice board.
 * Every C program starts running at the function called main().
 *
 * Flow:
 *   1. make sure the data folder/files exist
 *   2. if there is no admin yet, ask to create one
 *   3. show the main menu (Login / Exit) again and again
 *   4. after a login, open the admin or student dashboard
 */

/* Our own modules. Each header lists the functions we can call from that module. */
#include "admin/admin.h"     /* run_admin_dashboard() */
#include "auth/auth.h"       /* create_initial_admin(), login(), change_own_password() */
#include "storage/storage.h" /* initialize_storage() */
#include "student/student.h" /* run_student_dashboard() */
#include "users/users.h"     /* admin_exists() */
#include "utils/utils.h"     /* print_header(), read_int() */
#include <stdio.h>           /* puts(), printf(), fputs() */
#include <string.h>          /* strcmp() */

/* "int main(void)": main returns a whole number to the operating system
   (0 = finished normally, anything else = an error) and takes no inputs. */
int main(void) {
    int option; /* the menu number the user types */
    User user;  /* will hold the account of whoever logs in */

    /* Step 1: prepare the data files. */
    if (!initialize_storage()) {
        /* stderr is the "error output" stream, separate from normal output (stdout). */
        fputs("Storage initialization failed.\n", stderr);
        return 1; /* stop the program with an error code */
    }

    /* Step 2: keep asking until an admin account exists.
       A while-loop without { } repeats only the single statement after it. */
    while (!admin_exists())
        if (!create_initial_admin())
            puts("Initial admin setup was not completed. Try again.");

    /* Step 3: the main menu. "for (;;)" loops forever; option 2 ends the program with "return". */
    for (;;) {
        print_header("COLLEGE NOTICE BOARD SYSTEM");
        puts("1. Login\n2. Exit"); /* "\n" inside text starts a new line */

        /* "&option" gives read_int the address of option so it can store the number there. */
        if (!read_int("Select an option: ", &option)) {
            puts("Invalid selection.");
            continue; /* skip the rest and show the menu again */
        }
        if (option == 2) {
            puts("Goodbye.");
            return 0; /* end the program normally */
        }
        if (option != 1) {
            puts("Invalid selection.");
            continue;
        }

        /* Step 4: try to log in. On success, login() fills in "user". */
        if (login(&user)) {
            /* %s in printf is replaced by the text that follows (the email). */
            printf("Welcome, %s.\n", user.email);

            /* First-login rule: a student added by the admin must replace the
               temporary password before seeing the dashboard. */
            if (user.first_login) {
                puts("This is your first login. You must change your password before continuing.");
                change_own_password(&user); /* sets user.first_login to 0 on success */
                if (user.first_login) {
                    puts("Password was not changed. Logging out.");
                    continue; /* back to the main menu */
                }
            }

            /* Open the dashboard that matches the user's role.
               "!strcmp(a, b)" is true when the two texts are equal. */
            if (!strcmp(user.role, "admin"))
                run_admin_dashboard(&user);
            else if (!strcmp(user.role, "student"))
                run_student_dashboard(&user);
            else
                puts("Invalid account role.");
        }
    }
}
