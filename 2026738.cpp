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

void adminViewCustomers()
{
    if (custCount == 0)
    {
        cout << "No customers yet.\n";
        return;
    }
    cout << "\n" << left << setw(15) << "Username" << setw(24) << "Name" << setw(14) << "Phone"
         << setw(9) << "Rentals" << "Spent\n";
    cout << "-----------------------------------------------------------------\n";
    for (int i = 0; i < custCount; i++)
        cout << left << setw(15) << custUser[i] << setw(24) << custName[i] << setw(14) << custPhone[i]
             << setw(9) << custRentals[i] << (int)custSpent[i] << endl;
}

void adminRevenue()
{
    // row = category, column 0 = rentals, column 1 = money earned
    double report[TYPES][2] = {0};
    for (int i = 0; i < bookCount; i++)
    {
        if (bookStatus[i] == 1)
        {
            int t = bookCar[i] / 100 - 1;
            report[t][0]++;
            report[t][1] += bookBill[i];
        }
    }

    double grand = 0;
    int best = 0;
    cout << "\n" << left << setw(12) << "Category" << setw(10) << "Rentals" << "Revenue (Rs)\n";
    cout << "-------------------------------------\n";
    cout << fixed << setprecision(2);
    for (int t = 0; t < TYPES; t++)
    {
        cout << left << setw(12) << typeNames[t] << setw(10) << (int)report[t][0] << report[t][1] << endl;
        grand += report[t][1];
        if (report[t][0] > report[best][0])
            best = t;
    }
    cout << "-------------------------------------\n";
    cout << "Total revenue: Rs " << grand << endl;
    if (report[best][0] > 0)
        cout << "Most rented category: " << typeNames[best] << endl;
}

void registerCustomer()
{
    if (custCount >= MAX_CUST)
    {
        cout << "No more customers can be registered.\n";
        return;
    }
    string user = readWord("Choose a username (no spaces): ");
    if (user == ADMIN_USER || findUser(custUser, custCount, user) != -1)
    {
        cout << "Username already taken.\n";
        return;
    }
    custUser[custCount] = user;
    custPass[custCount] = readWord("Choose a password (no spaces): ");
    custName[custCount] = readLine("Full name: ");
    custPhone[custCount] = readWord("Phone number: ");
    custRentals[custCount] = 0;
    custSpent[custCount] = 0;
    custCount++;
    saveUsers();
    cout << "Account created. You can login now.\n";
}

// gives back the customer number or -1
int loginCustomer()
{
    for (int attempt = 1; attempt <= 3; attempt++)
    {
        string user = readWord("Username: ");
        string pass = readWord("Password: ");
        int c = findUser(custUser, custCount, user);
        if (c != -1 && custPass[c] == pass)
            return c;
        cout << "Wrong username or password. " << 3 - attempt << " tries left.\n";
    }
    return -1;
}

bool loginAdmin()
{
    string user = readWord("Admin username: ");
    string pass = readWord("Admin password: ");
    return (user == ADMIN_USER && pass == ADMIN_PASS);
}

void customerMenu(int c)
{
    int choice;
    do
    {
        cout << "\n----- Welcome " << custName[c] << " -----\n";
        cout << "1. Browse available cars\n";
        cout << "2. Book a car\n";
        cout << "3. Return a car\n";
        cout << "4. My invoices\n";
        cout << "5. My rental record and discount\n";
        cout << "0. Logout\n";
        choice = readInt("Choice: ", 0, 5);

        switch (choice)
        {
        case 1:
            browseCars();
            break;
        case 2:
            bookCarForCustomer(c);
            break;
        case 3:
            returnCarForCustomer(c);
            break;
        case 4:
            viewMyInvoices(c);
            break;
        case 5:
            showMyRecord(c);
            break;
        }
        if (choice != 0)
            waitForEnter();
    } while (choice != 0);
}

void adminMenu()
{
    int choice;
    do
    {
        cout << "\n----- Fleet Manager -----\n";
        cout << "1. View whole fleet\n";
        cout << "2. Add a new car\n";
        cout << "3. Update daily rate of a car\n";
        cout << "4. Update maintenance cost of a car\n";
        cout << "5. Remove a retired car\n";
        cout << "6. View active rentals\n";
        cout << "7. View all rental records\n";
        cout << "8. View customers\n";
        cout << "9. Revenue report\n";
        cout << "0. Logout\n";
        choice = readInt("Choice: ", 0, 9);

        int idx[MAX_CARS];
        int n;
        switch (choice)
        {
        case 1:
            n = filterFleet(fleet, carCount, -1, 0, false, idx);
            if (n == 0)
                cout << "Fleet is empty.\n";
            else
                printRows(fleet, idx, n);
            break;
        case 2:
            adminAddCar();
            break;
        case 3:
            adminUpdateRate();
            break;
        case 4:
            adminUpdateMaintenance();
            break;
        case 5:
            adminRemoveCar();
            break;
        case 6:
            adminViewRentals(true);
            break;
        case 7:
            adminViewRentals(false);
            break;
        case 8:
            adminViewCustomers();
            break;
        case 9:
            adminRevenue();
            break;
        }
        if (choice != 0)
            waitForEnter();
    } while (choice != 0);
}

int main()
{
    cout << fixed << setprecision(2);
    loadFleet();
    loadUsers();
    loadBookings();
    if (carCount == 0)
        addStartingCars();

    int choice;
    do
    {
        cout << "\n=========================================\n";
        cout << "   DriveEase: Car Rental & Fleet System\n";
        cout << "=========================================\n";
        cout << "1. Customer login\n";
        cout << "2. Register as new customer\n";
        cout << "3. Admin login\n";
        cout << "0. Exit\n";
        choice = readInt("Choice: ", 0, 3);

        switch (choice)
        {
        case 1:
        {
            int c = loginCustomer();
            if (c != -1)
                customerMenu(c);
            else
                cout << "Login failed.\n";
            break;
        }
        case 2:
            registerCustomer();
            break;
        case 3:
            if (loginAdmin())
                adminMenu();
            else
                cout << "Wrong admin details.\n";
            break;
        case 0:
            cout << "Goodbye.\n";
            break;
        }
    } while (choice != 0);

    return 0;
}
