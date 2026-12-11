/*
 * users.c
 * -------
 * Everything to do with user accounts: reading them from data/users.csv,
 * saving them back, finding, creating, deleting and printing them.
 *
 * General idea used in this file:
 *   1. load ALL users from the file into an array in memory,
 *   2. change the array (add / edit / remove a user),
 *   3. save the WHOLE array back to the file.
 */

#include "users.h"

#include "../storage/storage.h" /* USERS_FILE, MAX_USERS, csv_parse_line(), csv_write_field() */
#include "../utils/utils.h"     /* is_valid_email(), is_blank(), lowercase() */
#include <stdio.h>              /* FILE, fopen(), fgets(), fprintf(), rename(), remove() */
#include <string.h>             /* strcmp(), strcpy(), strncpy(), strlen() */

/*
 * Returns 1 if role is "admin" or "student".
 * strcmp(a, b) compares two strings and returns 0 when they are EQUAL,
 * so "!strcmp(...)" means "is equal".
 */
static int valid_role(const char *role) {
    return !strcmp(role, "admin") || !strcmp(role, "student");
}

int load_users(User users[], int capacity, int *count) {
    FILE *file = fopen(USERS_FILE, "r"); /* open the users file for reading */
    char line[1300];                     /* one line of text from the file */
    char fields[5][MAX_CSV_FIELD];       /* up to 5 values from that line: id, email, password, role, first_login */
    int n = 0;                           /* how many valid users we have stored so far */
    int got;                             /* how many values the current line had */
    int id;                              /* the id read from the current line */
    int admins = 0;                      /* how many admins we have accepted so far */

    *count = 0; /* start with "0 users" in case we stop early */
    if (!file)
        return 0; /* the file could not be opened */

    /* Read and ignore the first line: it is the header (column names). */
    fgets(line, sizeof(line), file);

    /* fgets returns NULL at the end of the file, which stops the loop. */
    while (fgets(line, sizeof(line), file)) {
        got = csv_parse_line(line, fields, 5);

        /* Older files have 4 columns (no first_login); newer ones have 5.
           Anything else is a broken line, so "continue" skips to the next line. */
        if (got != 4 && got != 5)
            continue;

        lowercase(fields[1]); /* emails are compared in lower case */

        /* Skip the line if ANY of these is true ("||" means OR):
           - the array is already full
           - the id is not a number (sscanf did not read exactly 1 value) or is not positive
           - the email is invalid, the password is blank, or the role is unknown
           - another user already has this id or this email (duplicate)
           - it is a second admin (only one admin is allowed) */
        if (n >= capacity || sscanf(fields[0], "%d", &id) != 1 || id <= 0 || !is_valid_email(fields[1]) ||
            is_blank(fields[2]) || !valid_role(fields[3]) || find_user_by_id(users, n, id) >= 0 ||
            find_user_by_email(users, n, fields[1]) >= 0 || (!strcmp(fields[3], "admin") && admins > 0))
            continue;

        /* The line is valid: copy its values into users[n].
           strncpy copies at most (LEN - 1) characters so we never overflow the array,
           then we put '\0' in the last slot to be sure the text is properly ended. */
        users[n].id = id;
        strncpy(users[n].email, fields[1], EMAIL_LEN - 1);
        users[n].email[EMAIL_LEN - 1] = 0;
        strncpy(users[n].password, fields[2], PASSWORD_LEN - 1);
        users[n].password[PASSWORD_LEN - 1] = 0;
        strncpy(users[n].role, fields[3], ROLE_LEN - 1);
        users[n].role[ROLE_LEN - 1] = 0;

        /* first_login is 1 only if the 5th column exists and is "1".
           A comparison like "a == b" gives 1 for true and 0 for false. */
        users[n].first_login = got == 5 && fields[4][0] == '1';

        if (!strcmp(users[n].role, "admin"))
            admins++;
        n++; /* one more user stored */
    }

    fclose(file);
    *count = n; /* tell the caller how many users were loaded */
    return 1;
}

int save_users(const User users[], int count) {
    /*
     * Safe saving: we never write directly over users.csv.
     *   1. write everything to a temporary file (users.tmp)
     *   2. rename the old users.csv to users.bak (backup)
     *   3. rename users.tmp to users.csv
     *   4. delete the backup
     * If anything fails half-way, the old data is still there.
     */
    FILE *file = fopen("data/users.tmp", "w");
    int i;
    if (!file)
        return 0;

    fputs("id,email,password,role,first_login\n", file); /* header line */

    for (i = 0; i < count; i++) {
        fprintf(file, "%d,", users[i].id);     /* %d prints a whole number */
        csv_write_field(file, users[i].email); /* adds quotes if needed */
        fputc(',', file);                      /* fputc writes a single character */
        csv_write_field(file, users[i].password);
        fputc(',', file);
        csv_write_field(file, users[i].role);
        /* "condition ? A : B" is the TERNARY operator: if condition is true use A, else B.
           Here it makes sure we always write exactly 1 or 0. */
        fprintf(file, ",%d\n", users[i].first_login ? 1 : 0);
    }

    /* fclose returns non-zero if the data could not be written completely. */
    if (fclose(file) != 0) {
        remove("data/users.tmp");
        return 0;
    }

    remove("data/users.bak"); /* delete any old backup (ignore errors) */
    if (rename(USERS_FILE, "data/users.bak") != 0) {
        remove("data/users.tmp");
        return 0;
    }
    /* If the final rename fails, put the backup back where it was. */
    if (rename("data/users.tmp", USERS_FILE) != 0) {
        rename("data/users.bak", USERS_FILE);
        return 0;
    }
    remove("data/users.bak");
    return 1;
}

int find_user_by_email(const User users[], int count, const char *email) {
    int i;
    /* Check every user one by one ("linear search"). */
    for (i = 0; i < count; i++)
        if (!strcmp(users[i].email, email))
            return i; /* found: return its position */
    return -1;        /* -1 means "not found" (no array position is negative) */
}

int find_user_by_id(const User users[], int count, int id) {
    int i;
    for (i = 0; i < count; i++)
        if (users[i].id == id)
            return i;
    return -1;
}

int count_admins(void) {
    User users[MAX_USERS];
    int count, i, admins = 0;
    if (!load_users(users, MAX_USERS, &count))
        return 0;
    for (i = 0; i < count; i++)
        if (!strcmp(users[i].role, "admin"))
            admins++;
    return admins;
}

int admin_exists(void) {
    /* "count_admins() > 0" is already 1 (true) or 0 (false), so we return it directly. */
    return count_admins() > 0;
}

int is_primary_admin_id(int id) {
    User users[MAX_USERS];
    int count, i;
    int primary = -1; /* the smallest admin id found so far (-1 = none yet) */
    if (!load_users(users, MAX_USERS, &count))
        return 0;
    for (i = 0; i < count; i++)
        if (!strcmp(users[i].role, "admin") && (primary < 0 || users[i].id < primary))
            primary = users[i].id;
    return primary == id;
}

/*
 * Reads users.csv using the same rules as load_users(), but instead of keeping
 * the users it only reports whether ANY line had to be skipped.
 * The program uses this to warn about a damaged file.
 */
int users_data_has_integrity_issues(void) {
    FILE *file = fopen(USERS_FILE, "r");
    char line[1300], fields[5][MAX_CSV_FIELD];
    User accepted[MAX_USERS]; /* the users that passed the checks (to spot duplicates) */
    int count = 0, got, id, admins = 0;
    int bad = 0; /* becomes 1 as soon as one bad line is seen */

    if (!file)
        return 0;
    fgets(line, sizeof(line), file); /* skip the header */

    while (fgets(line, sizeof(line), file)) {
        got = csv_parse_line(line, fields, 5);
        if (got != 4 && got != 5) {
            bad = 1;
            continue;
        }

        lowercase(fields[1]);
        if (count >= MAX_USERS || sscanf(fields[0], "%d", &id) != 1 || id <= 0 || !is_valid_email(fields[1]) ||
            is_blank(fields[2]) || !valid_role(fields[3]) || find_user_by_id(accepted, count, id) >= 0 ||
            find_user_by_email(accepted, count, fields[1]) >= 0 || (!strcmp(fields[3], "admin") && admins > 0)) {
            bad = 1;
            continue;
        }

        /* Remember this user so later duplicates can be detected. */
        accepted[count].id = id;
        strcpy(accepted[count].email, fields[1]);
        strcpy(accepted[count].role, fields[3]);
        if (!strcmp(fields[3], "admin"))
            admins++;
        count++;
    }
    fclose(file);
    return bad;
}

int create_user(const char *email, const char *password, const char *role) {
    User users[MAX_USERS];
    char normalized[EMAIL_LEN]; /* lower-case copy of the email */
    int count, i, max = 0;

    /* Reject missing (NULL) inputs and texts that are too long to store.
       sizeof(normalized) is the size of the array in bytes (here EMAIL_LEN). */
    if (!email || !password || !role || strlen(email) >= sizeof(normalized) || strlen(password) >= PASSWORD_LEN)
        return 0;

    strcpy(normalized, email); /* strcpy copies text from email into normalized */
    lowercase(normalized);

    /* Email must look valid and the password must have at least 6 characters. */
    if (!is_valid_email(normalized) || is_blank(password) || strlen(password) < 6)
        return 0;

    /* strcmp returns non-zero (true) when the strings are DIFFERENT,
       so this line means "role is neither admin nor student". */
    if (strcmp(role, "admin") && strcmp(role, "student"))
        return 0;

    /* Load the existing users. Stop if loading failed, the list is full,
       or this email is already taken. */
    if (!load_users(users, MAX_USERS, &count) || count >= MAX_USERS ||
        find_user_by_email(users, count, normalized) >= 0)
        return 0;

    /* Only one admin is allowed. */
    if (!strcmp(role, "admin") && admin_exists())
        return 0;

    /* New id = biggest existing id + 1. */
    for (i = 0; i < count; i++)
        if (users[i].id > max)
            max = users[i].id;

    /* Fill in the new user at the end of the array (position "count"). */
    users[count].id = max + 1;
    strcpy(users[count].email, normalized);
    strcpy(users[count].password, password);
    strcpy(users[count].role, role);
    /* Students get a temporary password from the admin, so they must change it
       on their first login (1). The admin chose their own password (0). */
    users[count].first_login = !strcmp(role, "student");

    return save_users(users, count + 1); /* save the list, now one user longer */
}

int delete_student(int id) {
    User users[MAX_USERS];
    int count, index, i;

    if (!load_users(users, MAX_USERS, &count))
        return 0;

    index = find_user_by_id(users, count, id);
    /* Fail if not found, or if it is not a student (the admin cannot be deleted). */
    if (index < 0 || strcmp(users[index].role, "student"))
        return 0;

    /* Remove the user by moving every user after it one place to the left.
       Assigning one struct to another (users[i] = users[i + 1]) copies all its fields. */
    for (i = index; i < count - 1; i++)
        users[i] = users[i + 1];

    return save_users(users, count - 1); /* save the list, now one user shorter */
}

int update_user_password(int id, const char *password) {
    User users[MAX_USERS];
    int count, index;

    /* The new password must exist, not be blank, be 6+ characters, fit in the
       array, and the users must load correctly. */
    if (!password || is_blank(password) || strlen(password) < 6 || strlen(password) >= PASSWORD_LEN ||
        !load_users(users, MAX_USERS, &count))
        return 0;

    index = find_user_by_id(users, count, id);
    if (index < 0)
        return 0;

    strcpy(users[index].password, password);
    users[index].first_login = 0; /* the user now has their own password */
    return save_users(users, count);
}

void display_students(void) {
    User users[MAX_USERS];
    int count, i;
    int found = 0; /* becomes 1 once at least one student is printed */

    if (!load_users(users, MAX_USERS, &count)) {
        puts("Unable to read users.");
        return;
    }

    puts("ID     Email");
    puts("----------------------------------------");
    for (i = 0; i < count; i++) {
        if (!strcmp(users[i].role, "student")) {
            /* %-6d prints the number left-aligned in a 6-character wide column. */
            printf("%-6d %s\n", users[i].id, users[i].email);
            found = 1;
        }
    }
    if (!found)
        puts("No students registered.");
}

void display_student_by_id(int id) {
    User users[MAX_USERS];
    int count, index;

    if (!load_users(users, MAX_USERS, &count)) {
        puts("Unable to read users.");
        return;
    }

    index = find_user_by_id(users, count, id);
    if (index < 0 || strcmp(users[index].role, "student")) {
        puts("Student not found.");
        return;
    }

    printf("Student ID: %d\nEmail: %s\n", users[index].id, users[index].email);
}
