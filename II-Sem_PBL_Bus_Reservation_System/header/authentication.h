#ifndef AUTHENTICATION_H
#define AUTHENTICATION_H

#define MAX_USERNAME 50
#define MAX_PASSWORD 50

typedef struct {
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
} User;

int login(User *currentUser);
void signup();
int validate_user(const char *username, const char *password);

#endif
