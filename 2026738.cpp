// DriveEase: Automated Car Rental & Fleet System
// CS-101 Computing & AI semester project, GIKI
// File: users_and_menus.cpp
// Member responsible for this file: Syed Muhammad Taha Muneer (2026738)
// Part 4: login, registration, admin reports, menus and main()
// Group members:
//   Muntazir Mehdi (2026610)
//   Muhammad Shais Abdullah (2026572)
//   Muhammad Subhan Zafar (2026578)
//   Syed Muhammad Taha Muneer (2026738)

#include "driveease.h"

void printBookingHeader()
{
    cout << "\n" << left << setw(8) << "No" << setw(14) << "Customer" << setw(7) << "Car"
         << setw(7) << "Days" << setw(9) << "Km" << setw(13) << "Bill" << "Status\n";
    cout << "---------------------------------------------------------------\n";
}
void printBooking(int i)
{
    cout << left << setw(8) << bookNo[i] << setw(14) << bookUser[i] << setw(7) << bookCar[i]
         << setw(7) << bookDays[i] << setw(9) << bookKm[i] << setw(13) << (int)bookBill[i]
         << (bookStatus[i] == 0 ? "Active" : "Returned") << endl;
}

// onlyActive true = cars that are out right now
void adminViewRentals(bool onlyActive)
{
    int shown = 0;
    printBookingHeader();
    for (int i = 0; i < bookCount; i++)
    {
        if (!onlyActive || bookStatus[i] == 0)
        {
            printBooking(i);
            shown++;
        }
    }
    if (shown == 0)
        cout << "Nothing to show.\n";
}
