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
