#ifndef SEATS_H
#define SEATS_H

void initializeSeats(int tripID);
void displaySeats(int tripID);
int isSeatAvailable(int tripID, int seatNum);
void bookSeat(int tripID, int seatNum);
void cancelSeat(int tripID, int seatNum);

#endif
