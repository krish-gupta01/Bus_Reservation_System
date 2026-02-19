#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/cancellation.h"
#include "header/booking.h"
#define BOOKING_FILE "files/tickets.txt"
#define SEAT_FILE "files/seats.txt"
#define TEMP_FILE "files/temp.txt"
#define CANCEL_FILE "files/cancel.txt"

void cancelBooking(const char *username) {
    FILE *file = fopen(BOOKING_FILE, "r");
    FILE *temp = fopen(TEMP_FILE, "w");
    FILE *cancelFile = fopen(CANCEL_FILE, "a");

    if (!file || !temp || !cancelFile) {
        printf("❌ Error opening files!\n");
        if (file) fclose(file);
        if (temp) fclose(temp);
        if (cancelFile) fclose(cancelFile);
        return;
    }

    char line[300], user[50], destination[100], time[20], seatNumbers[100];
    int tripID, numSeats;
    float totalPrice;
    int found = 0;

    printf("\n🎫 Your Bookings:\n");
    printf("-------------------------------------------------------\n");

    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "| %s | %d | %s | %s | %d | %f | %[^\n] |", user, &tripID, destination, time, &numSeats, &totalPrice, seatNumbers);
        if (strcmp(user, username) == 0) {
            found = 1;
            printf("🚌 Trip ID: %d\n", tripID);
            printf("📍 Destination: %s\n", destination);
            printf("⏰ Time: %s\n", time);
            printf("💺 Seats: %s\n", seatNumbers);
            printf("💰 Total Price: ₹%.2f\n", totalPrice);
            printf("-------------------------------------------------------\n");
        }
    }

    if (!found) {
        printf("❌ No bookings found for %s.\n", username);
        fclose(file);
        fclose(temp);
        fclose(cancelFile);
        remove(TEMP_FILE);
        return;
    }

    printf("\n-> Enter Trip ID to cancel: ");
    int cancelTripID;
    scanf("%d", &cancelTripID);

    rewind(file);
    found = 0;

    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "| %s | %d | %s | %s | %d | %f | %[^\n] |", user, &tripID, destination, time, &numSeats, &totalPrice, seatNumbers);

        if (strcmp(user, username) == 0 && tripID == cancelTripID) {
            found = 1;

            int seatNums[20], seatCount = 0;
            char *token = strtok(seatNumbers, ", ");
            while (token != NULL) {
                seatNums[seatCount++] = atoi(token);
                token = strtok(NULL, ", ");
            }

            restoreSeats(tripID, seatNums, seatCount);

            fprintf(cancelFile, "%s", line);  
            printf("\n\n\t\t\t✅ Booking for Trip ID %d has been canceled. Seats restored.\n\n", tripID);
            printf("\t - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - \n");
        } else {
            fprintf(temp, "%s", line);  
        }
    }

    fclose(file);
    if (fclose(temp) != 0) {
        printf("\n\n\t\t\t❌ Error closing temp file!\n\n");
        return;
    }
    fclose(cancelFile);

    if (rename(TEMP_FILE, BOOKING_FILE) != 0) {
        printf("\n\n\t\t\t❌ Error updating tickets file!\n\n");
    } else {
        printf("\n\n\t\t\t📄 Ticket successfully removed .\n");
        printf("\t - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - \n");
    }
}