// DriveEase: Automated Car Rental & Fleet System
// CS-101 Semester Project
// Muntazir Mehdi (2026610), Muhammad Shais Abdullah (2026572),
// Muhammad Subhan Zafar (2026578), Syed Muhammad Taha Muneer (2026738)

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

const int MAX_CARS = 100;
const int MAX_CUST = 100;
const int MAX_BOOK = 500;
const int TYPES = 4;

// columns of the fleet matrix
const int FCOLS = 5;
const int COL_ID = 0;
const int COL_CAT = 1;
const int COL_RATE = 2;     // daily rate
const int COL_STATUS = 3;   // 0 = available, 1 = rented
const int COL_MAINT = 4;    // maintenance cost per km

const string ADMIN_USER = "admin";
const string ADMIN_PASS = "admin123";
const double TAX = 0.16;
const double LATE_PENALTY = 0.5;   // late day costs 50% of daily rate extra

string typeNames[TYPES] = {"SUV", "Hatchback", "Jeep", "Sports"};

// other fixed costs for every category: column 0 = insurance per day, column 1 = cleaning fee
double extraCost[TYPES][2] = {
    {800, 1000},
    {400, 600},
    {900, 1500},
    {2500, 2500}
};

// fleet: one row for every car
double fleet[MAX_CARS][FCOLS];
string carModel[MAX_CARS];
int carCount = 0;

// customers
string custUser[MAX_CUST];
string custPass[MAX_CUST];
string custName[MAX_CUST];
string custPhone[MAX_CUST];
int custRentals[MAX_CUST];      // how many rentals completed
double custSpent[MAX_CUST];     // total money spent
int custCount = 0;

// booking records
int bookNo[MAX_BOOK];
string bookUser[MAX_BOOK];
int bookCar[MAX_BOOK];
int bookDays[MAX_BOOK];
int bookKm[MAX_BOOK];
double bookBill[MAX_BOOK];
int bookStatus[MAX_BOOK];       // 0 = active, 1 = returned
int bookCount = 0;


// ---------------- input functions ----------------

int readInt(string msg, int low, int high)
{
    int x;
    while (true)
    {
        cout << msg;
        cin >> x;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "That is not a number.\n";
        }
        else if (x < low || x > high)
        {
            cin.ignore(1000, '\n');
            cout << "Enter between " << low << " and " << high << ".\n";
        }
        else
        {
            cin.ignore(1000, '\n');
            return x;
        }
    }
}

double readDouble(string msg, double low)
{
    double x;
    while (true)
    {
        cout << msg;
        cin >> x;
        if (cin.fail() || x < low)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Wrong value, try again.\n";
        }
        else
        {
            cin.ignore(1000, '\n');
            return x;
        }
    }
}

string readWord(string msg)
{
    string s;
    cout << msg;
    cin >> s;
    cin.ignore(1000, '\n');
    return s;
}

string readLine(string msg)
{
    string s;
    do
    {
        cout << msg;
        getline(cin, s);
    } while (s == "");
    return s;
}

// spaces become _ before saving in a file and back again after loading
string addUnderscore(string s)
{
    for (int i = 0; i < (int)s.length(); i++)
        if (s[i] == ' ')
            s[i] = '_';
    return s;
}

string removeUnderscore(string s)
{
    for (int i = 0; i < (int)s.length(); i++)
        if (s[i] == '_')
            s[i] = ' ';
    return s;
}

void waitForEnter()
{
    string temp;
    cout << "\nPress Enter to continue...";
    getline(cin, temp);
}


// ---------------- file handling ----------------

void saveFleet()
{
    ofstream fout("fleet.txt");
    for (int i = 0; i < carCount; i++)
    {
        fout << (int)fleet[i][COL_ID] << " " << (int)fleet[i][COL_CAT] << " " << fleet[i][COL_RATE] << " "
             << (int)fleet[i][COL_STATUS] << " " << fleet[i][COL_MAINT] << " "
             << addUnderscore(carModel[i]) << endl;
    }
    fout.close();
}

void loadFleet()
{
    ifstream fin("fleet.txt");
    if (!fin)
        return;
    int id, cat, status;
    double rate, maint;
    string model;
    while (carCount < MAX_CARS && fin >> id >> cat >> rate >> status >> maint >> model)
    {
        fleet[carCount][COL_ID] = id;
        fleet[carCount][COL_CAT] = cat;
        fleet[carCount][COL_RATE] = rate;
        fleet[carCount][COL_STATUS] = status;
        fleet[carCount][COL_MAINT] = maint;
        carModel[carCount] = removeUnderscore(model);
        carCount++;
    }
    fin.close();
}

void saveUsers()
{
    ofstream fout("users.txt");
    for (int i = 0; i < custCount; i++)
    {
        fout << custUser[i] << " " << custPass[i] << " " << addUnderscore(custName[i]) << " "
             << custPhone[i] << " " << custRentals[i] << " " << custSpent[i] << endl;
    }
    fout.close();
}

void loadUsers()
{
    ifstream fin("users.txt");
    if (!fin)
        return;
    string name;
    while (custCount < MAX_CUST && fin >> custUser[custCount] >> custPass[custCount] >> name
           >> custPhone[custCount] >> custRentals[custCount] >> custSpent[custCount])
    {
        custName[custCount] = removeUnderscore(name);
        custCount++;
    }
    fin.close();
}

void saveBookings()
{
    ofstream fout("rentals.txt");
    for (int i = 0; i < bookCount; i++)
    {
        fout << bookNo[i] << " " << bookUser[i] << " " << bookCar[i] << " " << bookDays[i] << " "
             << bookKm[i] << " " << bookBill[i] << " " << bookStatus[i] << endl;
    }
    fout.close();
}

void loadBookings()
{
    ifstream fin("rentals.txt");
    if (!fin)
        return;
    while (bookCount < MAX_BOOK && fin >> bookNo[bookCount] >> bookUser[bookCount] >> bookCar[bookCount]
           >> bookDays[bookCount] >> bookKm[bookCount] >> bookBill[bookCount] >> bookStatus[bookCount])
    {
        bookCount++;
    }
    fin.close();
}


// ---------------- searching and sorting ----------------

// recursive search in the fleet matrix, checks the last row first
int findCarRow(double f[][FCOLS], int n, int id)
{
    if (n == 0)
        return -1;
    if ((int)f[n - 1][COL_ID] == id)
        return n - 1;
    return findCarRow(f, n - 1, id);
}

// recursive search in a string array (usernames)
int findUser(string arr[], int n, string target)
{
    if (n == 0)
        return -1;
    if (arr[n - 1] == target)
        return n - 1;
    return findUser(arr, n - 1, target);
}

void swapInts(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// sorts row numbers so the cheapest car (daily rate) comes first
void sortByRate(double f[][FCOLS], int idx[], int n)
{
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (f[idx[j]][COL_RATE] > f[idx[j + 1]][COL_RATE])
                swapInts(&idx[j], &idx[j + 1]);
}

// goes through the fleet with a pointer to every row and keeps the rows that match.
// cat = -1 means any category, maxRate = 0 means no budget limit
int filterFleet(double f[][FCOLS], int n, int cat, double maxRate, bool onlyFree, int result[])
{
    int count = 0;
    for (int i = 0; i < n; i++)
    {
        double *row = f[i];
        if (onlyFree && *(row + COL_STATUS) != 0)
            continue;
        if (cat != -1 && (int)*(row + COL_CAT) != cat)
            continue;
        if (maxRate > 0 && *(row + COL_RATE) > maxRate)
            continue;
        result[count] = i;
        count++;
    }
    return count;
}

void printRows(double f[][FCOLS], int idx[], int n)
{
    sortByRate(f, idx, n);
    cout << "\n" << left << setw(7) << "ID" << setw(22) << "Model" << setw(11) << "Category"
         << setw(12) << "Rate/day" << setw(12) << "Maint/km" << "Status\n";
    cout << "-------------------------------------------------------------------------\n";
    for (int i = 0; i < n; i++)
    {
        int k = idx[i];
        cout << left << setw(7) << (int)f[k][COL_ID] << setw(22) << carModel[k]
             << setw(11) << typeNames[(int)f[k][COL_CAT]] << setw(12) << (int)f[k][COL_RATE]
             << setw(12) << f[k][COL_MAINT] << (f[k][COL_STATUS] == 0 ? "Available" : "Rented") << endl;
    }
}


// ---------------- fleet (admin side) ----------------

int chooseType()
{
    cout << "\n";
    for (int t = 0; t < TYPES; t++)
        cout << t + 1 << ". " << typeNames[t] << endl;
    return readInt("Choose category: ", 1, TYPES) - 1;
}

// ids: SUV 101..., Hatchback 201..., Jeep 301..., Sports 401...
int makeCarId(int type)
{
    for (int n = 1; n < 100; n++)
    {
        int id = (type + 1) * 100 + n;
        if (findCarRow(fleet, carCount, id) == -1)
            return id;
    }
    return -1;
}

void addCar(int type, string model, double rate, double maint)
{
    fleet[carCount][COL_ID] = makeCarId(type);
    fleet[carCount][COL_CAT] = type;
    fleet[carCount][COL_RATE] = rate;
    fleet[carCount][COL_STATUS] = 0;
    fleet[carCount][COL_MAINT] = maint;
    carModel[carCount] = model;
    carCount++;
}

// runs only when fleet.txt is not there yet
void addStartingCars()
{
    addCar(0, "Toyota Fortuner", 8000, 18);
    addCar(0, "Kia Sportage", 6500, 15);
    addCar(1, "Suzuki Cultus", 3000, 6);
    addCar(1, "Toyota Vitz", 3500, 7);
    addCar(1, "Suzuki Swift", 3200, 6.5);
    addCar(2, "Suzuki Jimny", 6000, 12);
    addCar(2, "Jeep Wrangler", 9000, 20);
    addCar(3, "Honda Civic Type R", 14000, 30);
    addCar(3, "Ford Mustang GT", 18000, 40);
    saveFleet();
}

void adminAddCar()
{
    if (carCount >= MAX_CARS)
    {
        cout << "Fleet is full.\n";
        return;
    }
    int type = chooseType();
    string model = readLine("Model name: ");
    double rate = readDouble("Daily rental rate (Rs): ", 1);
    double maint = readDouble("Maintenance cost per km (Rs): ", 0);
    addCar(type, model, rate, maint);
    saveFleet();
    cout << "Car added. Its ID is " << (int)fleet[carCount - 1][COL_ID] << endl;
}

void adminUpdateRate()
{
    int id = readInt("Car ID: ", 100, 499);
    int k = findCarRow(fleet, carCount, id);
    if (k == -1)
    {
        cout << "No car with this ID.\n";
        return;
    }
    cout << carModel[k] << " current rate is Rs " << fleet[k][COL_RATE] << " per day\n";
    fleet[k][COL_RATE] = readDouble("New daily rate: ", 1);
    saveFleet();
    cout << "Rate updated.\n";
}

void adminUpdateMaintenance()
{
    int id = readInt("Car ID: ", 100, 499);
    int k = findCarRow(fleet, carCount, id);
    if (k == -1)
    {
        cout << "No car with this ID.\n";
        return;
    }
    cout << carModel[k] << " current maintenance cost is Rs " << fleet[k][COL_MAINT] << " per km\n";
    fleet[k][COL_MAINT] = readDouble("New cost per km: ", 0);
    saveFleet();
    cout << "Updated.\n";
}

void adminRemoveCar()
{
    int id = readInt("Car ID to remove: ", 100, 499);
    int k = findCarRow(fleet, carCount, id);
    if (k == -1)
    {
        cout << "No car with this ID.\n";
        return;
    }
    if (fleet[k][COL_STATUS] == 1)
    {
        cout << "This car is rented right now, cannot remove it.\n";
        return;
    }
    // move every row after k one step up
    for (int i = k; i < carCount - 1; i++)
    {
        for (int j = 0; j < FCOLS; j++)
            fleet[i][j] = fleet[i + 1][j];
        carModel[i] = carModel[i + 1];
    }
    carCount--;
    saveFleet();
    cout << "Car " << id << " removed from the fleet.\n";
}


// ---------------- pass by reference helpers ----------------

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


// ---------------- cost calculation ----------------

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


// ---------------- customer side ----------------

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
        cout << "Sorry, this car is already rented.\n";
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

    if (bookCount == 0)
        bookNo[bookCount] = 1001;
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


// ---------------- admin reports ----------------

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


// ---------------- login and register ----------------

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


// ---------------- menus ----------------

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
