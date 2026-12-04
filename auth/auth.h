#ifndef AUTH_H
#define AUTH_H
#include "../models/user.h"
int create_initial_admin(void);
int login(User *user);
void change_own_password(const User *user);
#endif
