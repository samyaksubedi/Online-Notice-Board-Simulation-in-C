#ifndef USER_H
#define USER_H

#define EMAIL_LEN 100
#define PASSWORD_LEN 100
#define ROLE_LEN 20

typedef struct
{
    int id;
    char email[EMAIL_LEN];
    char password[PASSWORD_LEN];
    char role[ROLE_LEN];
    int first_login;
} User;

#endif
