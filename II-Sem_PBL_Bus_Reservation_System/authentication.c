#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "header/authentication.h"

#define USERS_FILE "files/users.txt"

int login(User *currentUser) {
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];

    printf("-> Enter Username: ");
    scanf("%s", username);
    printf("-> Enter Password: ");
    scanf("%s", password);

    if (validate_user(username, password)) {
        strcpy(currentUser->username, username);
        strcpy(currentUser->password, password);
        printf("\n\n\t\t\t✅🔓 Login Successful!  Welcome, %s.\n\n", username);
        printf("\t - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - \n");
        return 1;
    }

    printf("\n\n\t\t\t❌ Invalid Credentials!");
    printf("\n\n\t  Invalid Username or Password. Please try again.\n\n");
    printf("\t - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - \n");
    return 0;
}

void signup() {
    FILE *file = fopen(USERS_FILE, "r");  
    if (!file) {
        printf("\n\n\t\t\t❌ Error opening user file!\n\n");
        return;
    }

    User newUser;
    printf("-> Choose a Username: ");
    scanf("%s", newUser.username);

    User temp;
    while (fscanf(file, "%s %s", temp.username, temp.password) != EOF) {
        if (strcmp(temp.username, newUser.username) == 0) {
            printf("\n\n\t\t\t❕ Username already taken! Please choose another.\n\n");
            fclose(file);
            return;  
        }
    }
    fclose(file);  

    file = fopen(USERS_FILE, "a");
    if (!file) {
        printf("\n\n\t\t\t❌ Error opening user file for writing!\n\n");
        return;
    }

    printf("-> Choose a Password: ");
    scanf("%s", newUser.password);

    fprintf(file, "%s %s\n", newUser.username, newUser.password);
    fclose(file);

    printf("\n\n\t\t\t✅🔓 Signup Successful! You can now login.\n\n");
    printf("\t - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - \n");
}

int validate_user(const char *username, const char *password) {
    FILE *file = fopen(USERS_FILE, "r");
    if (!file) return 0;

    User user;
    while (fscanf(file, "%s %s", user.username, user.password) != EOF) {
        if (strcmp(user.username, username) == 0 && strcmp(user.password, password) == 0) {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}