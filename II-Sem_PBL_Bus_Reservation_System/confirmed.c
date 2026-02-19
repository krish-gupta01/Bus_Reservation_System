#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TICKET_FILE "files/tickets.txt"
#define CONFIRMED_TICKET_FILE "files/confirmed.txt"
#define TEMP_FILE "temp.txt"

void finalizeTicket(const char *username) {
    FILE *file = fopen(TICKET_FILE, "r");
    FILE *temp = fopen(TEMP_FILE, "w");
    FILE *confirmedFile = fopen(CONFIRMED_TICKET_FILE, "a");

    if (!file || !temp || !confirmedFile) {
        printf("\n\n\t\t\t❌ Error opening files!\n\n");
        if (file) fclose(file);
        if (temp) fclose(temp);
        if (confirmedFile) fclose(confirmedFile);
        return;
    }

    char fileUsername[50], destination[100], time[10], seatNumbers[50];
    int tripID, numSeats;
    float totalPrice;
    int found = 0;

    char headerLine[256];
    if (fgets(headerLine, sizeof(headerLine), file)) {
        fprintf(temp, "%s", headerLine); 
    }

    printf("\n📌 Do you want to finalize your ticket? (yes/no): ");
    char response[10];
    scanf("%9s", response);
    while (getchar() != '\n');  

    if (strcmp(response, "yes") != 0) {
        printf("\n❕ Ticket is not finalized. You can finalize later.\n");
        fclose(file);
        fclose(temp);
        fclose(confirmedFile);
        return;
    }

    printf("\n🔍 Searching for your ticket in %s...\n", TICKET_FILE);

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        if (sscanf(line, " | %49s | %d | %99s | %9s | %d | %f | %49s |", 
                   fileUsername, &tripID, destination, time, &numSeats, &totalPrice, seatNumbers) == 7) {

            printf("🔎 Checking: Username=[%s] vs Input=[%s]\n", fileUsername, username);

            if (strcmp(fileUsername, username) == 0) {
                fprintf(confirmedFile, "%s", line);  
                found = 1;
                printf("✅ Ticket finalized: %s\n", username);
            } else {
                fprintf(temp, "%s", line);  
            }
        } else {
            fprintf(temp, "%s", line);  
        }
    }

    fclose(file);
    fclose(temp);
    fclose(confirmedFile);

    if (found) {
        remove(TICKET_FILE);
        rename(TEMP_FILE, TICKET_FILE);
        printf("\n✅ Your ticket has been finalized! 🎟️\n");
        printf("\n\n");
        printf("🎫 QR FOR YOUR TICKET : ⬇️\n");
        printf("\n\n");
        printf("■■■■■■■    ■■■ ■■■  ■■  ■■■■■■■\n");
        printf("■     ■ ■■■■■ ■   ■■ ■■ ■     ■\n");
        printf("■ ■■■ ■ ■  ■ ■  ■ ■     ■ ■■■ ■\n");
        printf("■ ■■■ ■ ■■   ■■■■ ■■    ■ ■■■ ■\n");
        printf("■ ■■■ ■ ■ ■ ■■   ■   ■  ■ ■■■ ■\n");
        printf("■     ■ ■■■■   ■ ■ ■■■  ■     ■\n");
        printf("■■■■■■■ ■  ■■ ■■■■  ■■  ■■■■■■■\n");
        printf("    ■■ ■■■■■■■ ■  ■   ■   ■  ■■\n");
        printf(" ■■ ■ ■ ■ ■ ■   ■    ■■ ■■■■  ■\n");
        printf(" ■■     ■ ■   ■■ ■  ■■  ■   ■  \n");
        printf("■■■■■■■  ■    ■     ■   ■ ■   ■\n");
        printf("■     ■    ■■■ ■■■   ■ ■   ■   \n");
        printf("■ ■■■ ■ ■   ■   ■ ■■ ■■ ■■ ■■  \n");
        printf("■ ■■■ ■  ■ ■ ■   ■       ■ ■■■■\n");
        printf("■ ■■■ ■ ■   ■■■ ■■■  ■■■ ■■    \n");
        printf("■     ■   ■ ■■■■■■■■■    ■■    \n");
        printf("■■■■■■■ ■ ■ ■■■   ■■ ■■ ■     ■\n");
    } else {
        printf("\n❌ No pending ticket found for your username.\n");
        remove(TEMP_FILE);
    }
}