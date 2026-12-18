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