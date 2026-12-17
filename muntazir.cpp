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