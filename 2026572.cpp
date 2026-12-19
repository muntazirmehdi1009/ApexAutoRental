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