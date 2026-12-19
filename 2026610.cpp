// DriveEase: Automated Car Rental & Fleet System
// CS-101 Computing & AI semester project, GIKI
// File: files_and_input.cpp
// Member responsible for this file: Muntazir Mehdi (2026610)
// Part 1: input checking, file saving and loading, and the global arrays
// Group members:
//   Muntazir Mehdi (2026610)
//   Muhammad Shais Abdullah (2026572)
//   Muhammad Subhan Zafar (2026578)
//   Syed Muhammad Taha Muneer (2026738)

#include "driveease.h"

// ---------- global data (declared with extern in driveease.h) ----------

string typeNames[TYPES] = {"SUV", "Hatchback", "Jeep", "Sports"};

// other fixed costs of every category: column 0 = insurance per day, column 1 = cleaning fee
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


// ---------- global data (defined in files_and_input.cpp) ----------
extern string typeNames[TYPES];
extern double extraCost[TYPES][2];

extern double fleet[MAX_CARS][FCOLS];
extern string carModel[MAX_CARS];
extern int carCount;

extern string custUser[MAX_CUST];
extern string custPass[MAX_CUST];
extern string custName[MAX_CUST];
extern string custPhone[MAX_CUST];
extern int custRentals[MAX_CUST];
extern double custSpent[MAX_CUST];
extern int custCount;

extern int bookNo[MAX_BOOK];
extern string bookUser[MAX_BOOK];
extern int bookCar[MAX_BOOK];
extern int bookDays[MAX_BOOK];
extern int bookKm[MAX_BOOK];
extern double bookBill[MAX_BOOK];
extern int bookStatus[MAX_BOOK];
extern int bookCount;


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