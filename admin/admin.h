/*
 * admin.h
 * -------
 * Declares the admin dashboard (the menu shown after the admin logs in
 * to the terminal version). The code itself is in admin.c.
 */

/* Include guard: prevents this file from being processed twice. */
#ifndef ADMIN_H
#define ADMIN_H

#include "../models/user.h" /* gives us the User type */

/* Shows the admin menu in a loop until the admin chooses "Logout".
   "User *admin" is a pointer to the logged-in admin's data. */
void run_admin_dashboard(User *admin);

#endif /* ADMIN_H */
