// driveease.h
// DriveEase: Automated Car Rental & Fleet System
// CS-101 Computing & AI semester project, GIKI
// Shared header: constants, global arrays and the headers (prototypes) of every function.
// Every .cpp file includes this file so that all files can use the same data and functions.
// Group members:
//   Muntazir Mehdi (2026610)
//   Muhammad Shais Abdullah (2026572)
//   Muhammad Subhan Zafar (2026578)
//   Syed Muhammad Taha Muneer (2026738)

#ifndef DRIVEEASE_H
#define DRIVEEASE_H

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

// ---------- constants ----------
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
const double LATE_PENALTY = 0.5;   // a late day costs 50% of the daily rate extra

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


// ---------- files_and_input.cpp  (Muntazir Mehdi (2026610)) ----------
int readInt(string msg, int low, int high);   // reads a whole number from the user and keeps asking until it is between low and high
double readDouble(string msg, double low);   // reads a decimal number (like a price) and keeps asking until it is valid
string readWord(string msg);   // reads one word (no spaces), used for usernames, passwords and answers like y/n
string readLine(string msg);   // reads a full line with spaces, used for names and car models
string addUnderscore(string s);   // changes spaces to _ so a name can be saved in a file
string removeUnderscore(string s);   // changes _ back to spaces after loading from a file
void waitForEnter();   // waits for the user to press Enter so the screen does not move away
void saveFleet();   // writes all cars into fleet.txt
void loadFleet();   // reads all cars from fleet.txt when the program starts
void saveUsers();   // writes all customers into users.txt
void loadUsers();   // reads all customers from users.txt
void saveBookings();   // writes all booking records into rentals.txt
void loadBookings();   // reads all booking records from rentals.txt

// ---------- fleet.cpp  (Muhammad Shais Abdullah (2026572)) ----------
int findCarRow(double f[][FCOLS], int n, int id);   // finds the row of a car ID in the fleet array (recursive), -1 if not found
int findUser(string arr[], int n, string target);   // finds the position of a username in the users array (recursive), -1 if not found
void swapInts(int *a, int *b);   // swaps two integers using pointers
void sortByRate(double f[][FCOLS], int idx[], int n);   // bubble sort: puts the cheapest car (daily rate) first
int filterFleet(double f[][FCOLS], int n, int cat, double maxRate, bool onlyFree, int result[]);   // uses a pointer to go through the fleet and collect cars matching category, budget and availability
void printRows(double f[][FCOLS], int idx[], int n);   // prints the chosen cars in a table, cheapest first
int chooseType();   // shows the 4 categories and returns the one the user picks
int makeCarId(int type);   // makes a new unique car ID for a category (101, 102, 201, ...)
void addCar(int type, string model, double rate, double maint);   // puts a new car at the end of the fleet arrays
void addStartingCars();   // adds the 9 starting cars the first time the program runs


























// ---------- users_and_menus.cpp  (Syed Muhammad Taha Muneer (2026738)) ----------
void printBookingHeader();   // prints the heading of the rentals table
void printBooking(int i);   // prints one row of the rentals table
void adminViewRentals(bool onlyActive);   // admin option: shows active rentals or all rentals
void adminViewCustomers();   // admin option: shows all customers with their totals
bool loginAdmin();   // checks the admin username and password
void customerMenu(int c);   // the menu a logged in customer sees (switch)
void adminMenu();   // the menu the admin sees (switch)
int main();   // loads the files and shows the main menu until the user exits

#endif
