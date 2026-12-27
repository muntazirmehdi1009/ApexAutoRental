// DriveEase: Automated Car Rental & Fleet System
// CS-101 Computing & AI semester project, GIKI
// File: billing.cpp
// Member responsible for this file: Muhammad Subhan Zafar (2026578)
// Part 3: booking, returning, bill calculation, discount and invoices
// Group members:
//   Muntazir Mehdi (2026610)
//   Muhammad Shais Abdullah (2026572)
//   Muhammad Subhan Zafar (2026578)
//   Syed Muhammad Taha Muneer (2026738)

#include "driveease.h"

void setStatus(double &status, int value)
{
    status = value;
}

void updateTotals(int &rentals, double &spent, double bill)
{
    rentals++;
    spent += bill;
}

// discount depends on the previous record of the customer
void getDiscount(int rentals, double spent, double &disc, string &tier)
{
    if (rentals >= 10)
    {
        disc = 15;
        tier = "Gold";
    }
    else if (rentals >= 5)
    {
        disc = 10;
        tier = "Silver";
    }
    else if (rentals >= 2)
    {
        disc = 5;
        tier = "Bronze";
    }
    else
    {
        disc = 0;
        tier = "New";
    }
    if (spent >= 200000)
        disc += 5;
}
// cost of renting for 'days' days. every day after day 3 gets 10% off
double rentalCost(double rate, int days)
{
    if (days == 0)
        return 0;
    double today = rate;
    if (days > 3)
        today = rate * 0.90;
    return today + rentalCost(rate, days - 1);
}

// value only, just to show the customer how much he saves
double savedByTier(double rate, int days)
{
    return rate * days - rentalCost(rate, days);
}

void calculateBill(int k, int daysCharged, int km, int lateDays, double disc,
                   double *rent, double *extras, double *maint, double *discAmt,
                   double *lateFee, double *tax, double *total)
{
    int t = (int)fleet[k][COL_CAT];
    *rent = rentalCost(fleet[k][COL_RATE], daysCharged);
    *extras = extraCost[t][0] * daysCharged + extraCost[t][1];
    *maint = fleet[k][COL_MAINT] * km;
    double subtotal = *rent + *extras + *maint;
    *discAmt = subtotal * disc / 100;
    *lateFee = lateDays * fleet[k][COL_RATE] * LATE_PENALTY;
    *tax = (subtotal - *discAmt + *lateFee) * TAX;
    *total = subtotal - *discAmt + *lateFee + *tax;
}
void writeInvoice(ostream &out, int b, int k, int lateDays, double disc, double rent, double extras,
                  double maint, double discAmt, double lateFee, double tax, double total)
{
    out << fixed << setprecision(2);
    out << "\n=========== DRIVEEASE INVOICE ===========\n";
    out << "Rental no    : " << bookNo[b] << endl;
    out << "Customer     : " << bookUser[b] << endl;
    out << "Car          : " << (int)fleet[k][COL_ID] << " " << carModel[k] << " ("
        << typeNames[(int)fleet[k][COL_CAT]] << ")\n";
    out << "Days charged : " << bookDays[b] << endl;
    out << "Km driven    : " << bookKm[b] << endl;
    out << "-----------------------------------------\n";
    out << "Rent (" << fleet[k][COL_RATE] << "/day)  : " << rent << endl;
    out << "Insurance + cleaning : " << extras << endl;
    out << "Maintenance (" << fleet[k][COL_MAINT] << "/km) : " << maint << endl;
    out << "Discount " << disc << "%  : -" << discAmt << endl;
    out << "Late fee (" << lateDays << " days) : " << lateFee << endl;
    out << "Tax 16%      : " << tax << endl;
    out << "-----------------------------------------\n";
    out << "TOTAL        : Rs " << total << endl;
    out << "=========================================\n";
}
int findActiveBooking(string user)
{
    for (int i = 0; i < bookCount; i++)
        if (bookUser[i] == user && bookStatus[i] == 0)
            return i;
    return -1;
}

// returns how many cars were shown
int browseCars()
{
    cout << "\n1. Filter by category\n2. Filter by maximum daily budget\n3. Show all available cars\n";
    int ch = readInt("Choice: ", 1, 3);
    int cat = -1;
    double budget = 0;
    if (ch == 1)
        cat = chooseType();
    else if (ch == 2)
        budget = readDouble("Maximum rate per day (Rs): ", 1);

    int idx[MAX_CARS];
    int n = filterFleet(fleet, carCount, cat, budget, true, idx);
    if (n == 0)
        cout << "No available car matches this.\n";
    else
        printRows(fleet, idx, n);
    return n;
}
void bookCarForCustomer(int c)
{
    string user = custUser[c];
    if (findActiveBooking(user) != -1)
    {
        cout << "You already have a car. Return it first.\n";
        return;
    }
    if (bookCount >= MAX_BOOK)
    {
        cout << "Booking records are full.\n";
        return;
    }
    if (browseCars() == 0)
        return;
    
       int id = readInt("\nEnter the ID of the car you want: ", 100, 499);
    int k = findCarRow(fleet, carCount, id);
    if (k == -1)
    {
        cout << "There is no car with this ID.\n";
        return;
    }
    if (fleet[k][COL_STATUS] != 0)
    {
        cout << " Sorry, thiss car is already rented.\n";
        return;
    }
        int days = readInt("Number of days (1-30): ", 1, 30);
    int expectedKm = readInt("Approximate km you will drive: ", 0, 20000);

    double disc;
    string tier;
    getDiscount(custRentals[c], custSpent[c], disc, tier);

    double rent, extras, maint, discAmt, lateFee, tax, total;
    calculateBill(k, days, expectedKm, 0, disc, &rent, &extras, &maint, &discAmt, &lateFee, &tax, &total);

    cout << fixed << setprecision(2);
    cout << "\nRent for " << days << " days: Rs " << rent << endl;
    if (days > 3)
        cout << "(multi-day discount saves you Rs " << savedByTier(fleet[k][COL_RATE], days) << ")\n";
    cout << "Your level is " << tier << ", discount " << disc << "%\n";
    cout << "Estimated total: Rs " << total << " (final bill uses real km)\n";

       string ans = readWord("Confirm booking? (y/n): ");
    if (ans != "y" && ans != "Y")
    {
        cout << "Booking cancelled.\n";
        return;
    }
       if (bookCount == 0){
    bookNo[bookCount] = 1001;}
else
    bookNo[bookCount] = bookNo[bookCount - 1] + 1;

bookUser[bookCount] = user;
bookCar[bookCount] = id;
bookDays[bookCount] = days;
bookKm[bookCount] = 0;
bookBill[bookCount] = 0;
bookStatus[bookCount] = 0;

bookCount++;

setStatus(fleet[k][COL_STATUS], 1);

saveBookings();
saveFleet();

cout << "Booked! Rental number " << bookNo[bookCount - 1] << ".\n";
}
void returnCarForCustomer(int c)
{
    string user = custUser[c];
    int id = readInt("Enter the ID of the car you are returning: ", 100, 499);

    int b = -1;
    for (int i = 0; i < bookCount; i++)
        if (bookUser[i] == user && bookCar[i] == id && bookStatus[i] == 0)
            b = i;
    if (b == -1)
    {
        cout << "You have not rented this car.\n";
        return;
    }
    int k = findCarRow(fleet, carCount, id);
    if (k == -1)
{
    cout << "Car not found in fleet.\n";
    return;
}

    int actualDays = readInt("For how many days did you keep it: ", 1, 90);
    int km = readInt("Total km driven: ", 0, 100000);

    int lateDays;
    int daysCharged;
    if (actualDays > bookDays[b])
    {
        lateDays = actualDays - bookDays[b];
        daysCharged = actualDays;
    }
    else
    {
        lateDays = 0;
        daysCharged = bookDays[b];
    }

    double disc;
    string tier;
    getDiscount(custRentals[c], custSpent[c], disc, tier);

    double rent, extras, maint, discAmt, lateFee, tax, total;
    calculateBill(k, daysCharged, km, lateDays, disc, &rent, &extras, &maint, &discAmt, &lateFee, &tax, &total);

    bookDays[b] = daysCharged;
    bookKm[b] = km;
    bookBill[b] = total;
    bookStatus[b] = 1;
    setStatus(fleet[k][COL_STATUS], 0);
    updateTotals(custRentals[c], custSpent[c], total);
        writeInvoice(cout, b, k, lateDays, disc, rent, extras, maint, discAmt, lateFee, tax, total);

    ofstream inv("invoices.txt", ios::app);
    inv << "INVOICE|" << bookNo[b] << "|" << user << endl;
    writeInvoice(inv, b, k, lateDays, disc, rent, extras, maint, discAmt, lateFee, tax, total);
    inv.close();

    saveBookings();
    saveFleet();
    saveUsers();
    cout << "Car returned. Invoice saved.\n";
}
void viewMyInvoices(int c)
{
    ifstream fin("invoices.txt");
    if (!fin)
    {
        cout << "No invoices yet.\n";
        return;
    }
    string line;
    bool show = false;
    bool any = false;
    while (getline(fin, line))
    {
        if (line.substr(0, 8) == "INVOICE|")
        {
            int p = line.rfind('|');
            show = (line.substr(p + 1) == custUser[c]);
            if (show)
                any = true;
        }
        else if (show)
        {
            cout << line << endl;
        }
    }
    fin.close();
    if (!any)
        cout << "You have no invoices yet.\n";
}
void showMyRecord(int c)
{
    double disc;
    string tier;
    getDiscount(custRentals[c], custSpent[c], disc, tier);

    cout << "\nName: " << custName[c] << "\nCompleted rentals: " << custRentals[c]
         << "\nTotal spent: Rs " << fixed << setprecision(2) << custSpent[c] << "\nLevel: " << tier
         << "\nDiscount on next rental: " << disc << "%\n";

    if (custRentals[c] < 2)
        cout << "Complete " << 2 - custRentals[c] << " more rental(s) for 5% off.\n";
    else if (custRentals[c] < 5)
        cout << "Complete " << 5 - custRentals[c] << " more rental(s) for 10% off.\n";
    else if (custRentals[c] < 10)
        cout << "Complete " << 10 - custRentals[c] << " more rental(s) for 15% off.\n";

         cout << "\nYour rentals:\n";
    bool any = false;
    for (int i = 0; i < bookCount; i++)
    {
        if (bookUser[i] == custUser[c])
        {
            cout << "  #" << bookNo[i] << "  car " << bookCar[i] << "  " << bookDays[i] << " days  "
                 << bookKm[i] << " km  Rs " << bookBill[i] << (bookStatus[i] == 0 ? "  (still out)" : "") << endl;
            any = true;
        }
    }
    if (!any)
        cout << "  none yet\n";
}







