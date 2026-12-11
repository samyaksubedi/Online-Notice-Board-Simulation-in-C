/*
 * auth.h
 * ------
 * "auth" is short for "authentication" = checking who the user is.
 * This header lists (declares) the functions that auth.c provides, so other
 * files can call them. A declaration only tells the compiler the function's
 * name, what it takes and what it returns; the real code lives in auth.c.
 */

/* Include guard: prevents this file from being processed twice. */
#ifndef AUTH_H
#define AUTH_H

/* We need the User type, which is defined in user.h.
   "../" means "go up one folder" from the auth folder. */
#include "../models/user.h"

/* Asks for an email and password in the terminal and creates the very first
   admin account. Returns 1 on success, 0 on failure. "void" in the brackets
   means the function takes no inputs. */
int create_initial_admin(void);

/* Asks for an email and password and checks them.
   On success it copies the matching user into *user and returns 1.
   "User *user" is a POINTER: it holds the address of a User variable that
   belongs to the caller, so this function can fill it in. */
int login(User *user);

/* Lets a logged-in user change their own password (terminal version).
   On success it also updates the password inside *user. */
void change_own_password(User *user);

#endif /* AUTH_H */
