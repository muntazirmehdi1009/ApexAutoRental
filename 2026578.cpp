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