// DriveEase: Automated Car Rental & Fleet System
// CS-101 Computing & AI semester project, GIKI
// File: fleet.cpp
// Member responsible for this file: Muhammad Shais Abdullah (2026572)
// Part 2: searching, sorting, filtering and fleet management (admin)
// Group members:
//   Muntazir Mehdi (2026610)
//   Muhammad Shais Abdullah (2026572)
//   Muhammad Subhan Zafar (2026578)
//   Syed Muhammad Taha Muneer (2026738)

#include "driveease.h"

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
