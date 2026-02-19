# 🚌 Bus Reservation System

A command-line based Bus Reservation System developed in C language as a semester project. This system allows users to book bus tickets, view their bookings, and manage reservations efficiently.

## 📋 Features

- **User Authentication**
  - Secure login system
  - New user registration
  - Session management

- **Booking Management**
  - View available trips
  - Book bus tickets
  - View booking details
  - Cancel bookings
  - Finalize ticket purchase

- **Admin Features**
  - Add new bus routes
  - Manage bus schedules
  - View all bookings

## 🛠️ Prerequisites

- GCC Compiler or any C compiler
- Basic C development environment
- Standard C libraries

## 🚀 Getting Started

### Compilation

To compile the project, run the following command in your terminal:

```bash
gcc -o bus_system main.c authentication.c booking.c cancellation.c confirmed.c trip.c
```

### Execution

After successful compilation, run the program using:

```bash
./bus_system
```

## 📂 Project Structure

```
PBL naitik/
├── authentication.c    # Handles user authentication
├── booking.c          # Manages ticket booking
├── cancellation.c     # Handles ticket cancellation
├── confirmed.c        # Manages confirmed bookings
├── files/             # Data storage directory
├── header/            # Header files
│   ├── authentication.h
│   ├── booking.h
│   ├── cancellation.h
│   ├── confirmed.h
│   └── trip.h
├── main.c             # Main program entry
├── trip.c             # Manages trip information
└── demo_photos/       # Directory for demo screenshots
```

## 📝 Usage

1. **Login/Signup**
   - Choose to login with existing credentials or create a new account
   - Follow the on-screen instructions

2. **Main Menu**
   - New Booking: Book a new bus ticket
   - View Ticket: Check your existing bookings
   - Cancel Ticket: Cancel a booking
   - Finalize Ticket: Complete your booking process
   - Logout: Exit the system

## 📸 Demo

Demo screenshots can be found in the `demo_photos` directory. Add your screenshots to showcase the application's interface and features.

## 👨‍💻 Author

Krish Gupta

## 📅 Last Updated

February 2024
