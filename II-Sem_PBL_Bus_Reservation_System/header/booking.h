#ifndef BOOKING_H
#define BOOKING_H

#include "trip.h"

#define BOOKING_FILE "files/tickets.txt"
#define SEAT_FILE "files/seats.txt"


void displaySeats(int tripID);
void updateSeats(int tripID, int seatNums[], int numSeats); // ✅ Fixed function signature
void bookTicket(const char *username);
void restoreSeats(int tripID, int seatNums[], int numSeats); // ✅ Fixed (restoreSeats should also match the array version)
void viewTicket(const char *username);

#endif
