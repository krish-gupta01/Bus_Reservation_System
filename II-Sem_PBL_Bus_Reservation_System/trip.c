#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/trip.h"
#define TRIP_FILE "files/trip.txt"

void displayTrips() {
    FILE *file = fopen(TRIP_FILE, "r");
    if (!file) {
        printf("❌ Error opening trip file!\n");
        return;
    }

    printf("\n🚍 Available Trips:\n");
    printf("ID   Destination        Time   Price   Seats\n");

    Trip trip;
    while (fscanf(file, "%d %s %s %d %d", 
                  &trip.tripID, trip.destination, trip.time, 
                  &trip.price, &trip.totalSeats) != EOF) {
        printf("%-4d %-20s %-6s ₹%-5d %d\n", 
               trip.tripID, trip.destination, trip.time, 
               trip.price, trip.totalSeats);
    }

    fclose(file);
}

Trip getTrip(int tripID) {
    FILE *file = fopen(TRIP_FILE, "r");
    if (!file) return (Trip){-1, "", "", 0, 0};

    Trip trip;
    while (fscanf(file, "%d %s %s %d %d", 
                  &trip.tripID, trip.destination, trip.time, 
                  &trip.price, &trip.totalSeats) != EOF) {
        if (trip.tripID == tripID) {
            fclose(file);
            return trip;
        }
    }

    fclose(file);
    return (Trip){-1, "", "", 0, 0};  
}