#include "admin/admin.h"
#include "auth/auth.h"
#include "storage/storage.h"
#include "student/student.h"
#include "users/users.h"
#include "utils/utils.h"
#include <stdio.h>
#include <string.h>
int main(void)
{
    int option;
    User user;
    if (!initialize_storage())
    {
        fputs("Storage initialization failed.\n", stderr);
        return 1;
    }
    while (!admin_exists())
        if (!create_initial_admin())
            puts("Initial admin setup was not completed. Try again.");
    for (;;)
    {
        print_header("COLLEGE NOTICE BOARD SYSTEM");
        puts("1. Login\n2. Exit");
        if (!read_int("Select an option: ", &option))
        {
            puts("Invalid selection.");
            continue;
        }
        if (option == 2)
        {
            puts("Goodbye.");
            return 0;
        }
        if (option != 1)
        {
            puts("Invalid selection.");
            continue;
        }
        if (login(&user))
        {
            printf("Welcome, %s.\n", user.email);
            if (user.first_login)
            {
                puts("This is your first login. You must change your password before continuing.");
                change_own_password(&user);
                if (user.first_login)
                {
                    puts("Password was not changed. Logging out.");
                    continue;
                }
            }
            if (!strcmp(user.role, "admin"))
                run_admin_dashboard(&user);
            else if (!strcmp(user.role, "student"))
                run_student_dashboard(&user);
            else
                puts("Invalid account role.");
        }
    }
}
