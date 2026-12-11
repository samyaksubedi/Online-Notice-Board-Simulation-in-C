/*
 * student.h
 * ---------
 * Declares the student dashboard (the menu shown after a student logs in
 * to the terminal version). The code itself is in student.c.
 */

/* Include guard: prevents this file from being processed twice. */
#ifndef STUDENT_H
#define STUDENT_H

#include "../models/user.h" /* gives us the User type */

/* Shows the student menu in a loop until the student chooses "Logout".
   "User *student" is a pointer to the logged-in student's data. */
void run_student_dashboard(User *student);

#endif /* STUDENT_H */
