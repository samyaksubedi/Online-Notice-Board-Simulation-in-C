/*
 * user.h
 * ------
 * Describes what a "User" looks like in our program.
 * A user is either the admin or a student.
 */

/*
 * "Include guard".
 * If two different files both #include "user.h", the compiler would see the
 * same struct twice and complain. These three lines (#ifndef / #define /
 * #endif) make sure the contents are only read ONCE:
 *   - #ifndef USER_H  -> "if USER_H has NOT been defined yet..."
 *   - #define USER_H  -> "...define it now, and read the code below"
 *   - #endif          -> end of the protected area
 * The second time, USER_H already exists, so everything is skipped.
 */
#ifndef USER_H
#define USER_H

/*
 * #define creates a named constant (a "macro").
 * Before compiling, the compiler replaces every EMAIL_LEN with 100, and so on.
 * Using names instead of plain numbers makes the code easier to read and
 * lets us change a size in just one place.
 */
#define EMAIL_LEN    100 /* maximum characters for an email (including the ending '\0') */
#define PASSWORD_LEN 100 /* maximum characters for a password */
#define ROLE_LEN     20  /* maximum characters for the role text ("admin" / "student") */

/*
 * "typedef struct { ... } User;"
 * A struct groups several related variables into one package.
 * "typedef" gives that package a short name, so we can write
 *     User u;
 * instead of the longer
 *     struct SomeName u;
 */
typedef struct {
    int id;                      /* unique number for each user, e.g. 1, 2, 3 */
    char email[EMAIL_LEN];       /* a char array is how C stores text (a "string") */
    char password[PASSWORD_LEN]; /* stored as plain text in this simple project */
    char role[ROLE_LEN];         /* either "admin" or "student" */
    int first_login;             /* 1 = must change password at next login, 0 = normal */
} User;

#endif /* USER_H */
