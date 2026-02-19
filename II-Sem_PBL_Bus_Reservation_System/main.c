#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/authentication.h"
#include "header/trip.h"
#include "header/booking.h"
#include "header/cancellation.h"
#include "header/confirmed.h"

int main() {
    User currentUser;
    int choice;
    int isLoggedIn = 0;  

    while (1) {
        printf("\n");
        printf("    +===================================================================================+\n");
        printf("\t\t\t        🚌 BUS RESERVATION SYSTEM 🚍\n");
        printf("    +===================================================================================+\n\n\n");
        
        printf("\t1). Login \t\t\t\t\t\t\t 2). Signup\n\t\t\t\t   3). Exit\n\n\n -> Enter Your Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            if (login(&currentUser)) {
                isLoggedIn = 1;
                break; 
            }
        } else if (choice == 2) {
            signup();
        } else {
            exit(0);
        }
    }

    while (isLoggedIn) {
        printf("\n");
        printf("    +-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-+\n");
        printf("\n  1). New Booking\t\t\t2). View Ticket\t\t\t3). Cancel Ticket \n\n\n\n\t\t\t 4). Finalize Ticket \t\t\t5). Logout\n\n\n-> Enter Choice: ");
        scanf("%d", &choice);

        if (choice == 1) 
            bookTicket(currentUser.username);  
        else if (choice == 2) 
            viewTicket(currentUser.username);  
        else if (choice == 3) 
            cancelBooking(currentUser.username); 
        else if (choice == 4) 
            finalizeTicket(currentUser.username); 
        else 
            isLoggedIn = 0;  
    }
    return 0;
}