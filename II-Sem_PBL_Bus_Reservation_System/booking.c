#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/trip.h"
#include "header/booking.h"
#define TICKET_FILE "files/tickets.txt"
#define SEAT_FILE "files/seats.txt"

void displaySeats(int tripID) {
    FILE *file = fopen(SEAT_FILE, "r");
    if (!file) {
        printf("\n\n\t\t\t❌ Error opening seats file!\n\n");
        return;
    }

    char line[200];
    int id;
    char seats[20][3]; 
    int found = 0;
    
    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%d %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s", 
               &id, seats[0], seats[1], seats[2], seats[3], seats[4], seats[5], seats[6], 
               seats[7], seats[8], seats[9], seats[10], seats[11], seats[12], seats[13], 
               seats[14], seats[15], seats[16], seats[17], seats[18], seats[19]);

        if (id == tripID) {
            found = 1;
            printf("\n🚌 Seating Layout for Trip ID: %d\n", tripID);
            printf("+--------------------------------+\n");

            for (int i = 0; i < 20; i++) {
                if (i % 4 == 0) printf("\n");
                printf("%s  ", seats[i]); 
            }

            printf("\n+--------------------------------+\n");
            break;
        }
    }

    if (!found) {
        printf("\n\n\t\t\t❌ No seat data found for Trip ID: %d\n", tripID);
    }

    fclose(file);
}

void updateSeats(int tripID, int seatNums[], int numSeats) {
    FILE *file = fopen(SEAT_FILE, "r");
    FILE *temp = fopen("files/temp.txt", "w");
    if (!file || !temp) {
        printf("\n\n\t\t\t❌ Error opening seat files!\n");
        return;
    }

    char line[200];
    int id;
    char seats[20][3];

    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%d %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s", 
               &id, seats[0], seats[1], seats[2], seats[3], seats[4], seats[5], seats[6], 
               seats[7], seats[8], seats[9], seats[10], seats[11], seats[12], seats[13], 
               seats[14], seats[15], seats[16], seats[17], seats[18], seats[19]);

        if (id == tripID) {
            for (int i = 0; i < numSeats; i++) {
                int index = seatNums[i] - 1;
                if (strcmp(seats[index], "XX") == 0) {
                    printf("\n\n\t\t\t❌ Seat %d is already booked!\n", seatNums[i]);
                    fclose(file);
                    fclose(temp);
                    remove("files/temp.txt");
                    return;
                }
                strcpy(seats[index], "XX"); 
            }
        }
        fprintf(temp, "%d ", id);
        for (int i = 0; i < 20; i++) fprintf(temp, "%s ", seats[i]);
        fprintf(temp, "\n");
    }

    fclose(file);
    fclose(temp);
    remove(SEAT_FILE);
    rename("files/temp.txt", SEAT_FILE);
}

void restoreSeats(int tripID, int seatNums[], int numSeats) {
    FILE *file = fopen(SEAT_FILE, "r");
    FILE *temp = fopen("files/tomp.txt", "w");
    if (!file || !temp) {
        printf("\n\n\t\t\t❌ Error opening seat files!\n");
        return;
    }

    char line[200];
    int id;
    char seats[20][3];

    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%d %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s", 
               &id, seats[0], seats[1], seats[2], seats[3], seats[4], seats[5], seats[6], 
               seats[7], seats[8], seats[9], seats[10], seats[11], seats[12], seats[13], 
               seats[14], seats[15], seats[16], seats[17], seats[18], seats[19]);

        if (id == tripID) {
            for (int i = 0; i < numSeats; i++) {
                int index = seatNums[i] - 1;
                if (strcmp(seats[index], "XX") == 0) {
                    sprintf(seats[index], "%02d", seatNums[i]); 
                }
            }
        }

        fprintf(temp, "%d ", id);
        for (int i = 0; i < 20; i++) fprintf(temp, "%s ", seats[i]);
        fprintf(temp, "\n");
    }

    fclose(file);
    fclose(temp);
    remove(SEAT_FILE);
    rename("files/tomp.txt", SEAT_FILE);
}

void bookTicket(const char *username) {
    displayTrips();
    
    int tripID, numSeats, seatNum, selectedSeats[20];
    printf("\n-> Enter Trip ID to Book: ");
    scanf("%d", &tripID);

    Trip trip = getTrip(tripID);
    if (trip.tripID == -1) {
        printf("\n\n\t\t\t❌ Invalid Trip Selection!\n");
        return;
    }
    printf("-> Enter Number of Seats: ");
    scanf("%d", &numSeats);
    displaySeats(tripID);
    for (int i = 0; i < numSeats; i++) {
        int alreadySelected;
        do {
            alreadySelected = 0;
            printf("~ Select seat number for Passenger %d: ", i + 1);
            scanf("%d", &seatNum);

            if (seatNum < 1 || seatNum > 20) {
                printf("\n\n\t\t\t❌ Invalid seat number! Please select a number between 1-20.\n");
                continue;
            }

            for (int j = 0; j < i; j++) {
                if (selectedSeats[j] == seatNum) {
                    alreadySelected = 1;
                    printf("\n\n\t\t\t❌ You have already selected seat %d!\n", seatNum);
                    break;
                }
            }
        } while (seatNum < 1 || seatNum > 20 || alreadySelected);

        selectedSeats[i] = seatNum;
    }
    updateSeats(tripID, selectedSeats, numSeats);

    FILE *file = fopen(TICKET_FILE, "a");
    if (!file) {
        printf("❌ Error opening ticket file!\n");
        return;
    }

    char seatNumbers[100] = "";
    for (int i = 0; i < numSeats; i++) {
        char temp[5];
        sprintf(temp, "%d", selectedSeats[i]);
        strcat(seatNumbers, temp);
        if (i < numSeats - 1) strcat(seatNumbers, ", ");
    }

    float totalPrice = numSeats * trip.price;

    fprintf(file, "| %s | %d | %s | %s | %d | %.2f | %s |\n", 
            username, tripID, trip.destination, trip.time, numSeats, totalPrice, seatNumbers);
    fclose(file);

    printf("\n\n\t\t\t✅ Booking Confirmed! Your seats are reserved.\n");
    printf("\t - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - \n");
}

void viewTicket(const char *username) {
    FILE *file = fopen(TICKET_FILE, "r");
    if (!file) {
        printf("❌ Error opening ticket file!\n");
        return;
    }

    char line[300];
    char user[50], destination[100], time[20];
    int tripID, numSeats;
    float totalPrice;
    char seatNumbers[100];
    int found = 0;

    printf("\n🎫 Your Tickets:\n");
    printf("\t     - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  \n");

    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "| %s | %d | %s | %s | %d | %f | %[^\n] |", 
               user, &tripID, destination, time, &numSeats, &totalPrice, seatNumbers);
        
        if (strcmp(user, username) == 0) {
            found = 1;
            printf("|   🚌 Trip ID: %d\n", tripID);
            printf("|   📍 Destination: %s\n", destination);
            printf("|   ⏰ Time: %s\n", time);
            printf("|   💺 Seats: %s\n", seatNumbers);
            printf("|   💰 Total Price: ₹%.2f\n", totalPrice);
            printf("\t     - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -  \n");
        }
    }

    if (!found) {
        printf("❌ No bookings found for %s.\n", username);
    }

    fclose(file);
}