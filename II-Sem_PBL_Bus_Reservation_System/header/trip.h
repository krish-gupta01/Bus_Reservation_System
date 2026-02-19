#ifndef TRIP_H
#define TRIP_H

typedef struct {
    int tripID;
    char destination[50];
    char time[10];
    int price;
    int totalSeats; 
} Trip;

void displayTrips();
Trip getTrip(int tripID);

#endif
