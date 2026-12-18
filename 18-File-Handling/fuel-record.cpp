#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main()
{
    ofstream fuelFile;

    // Open the file for writing
    fuelFile.open("fuel.txt", ios::out);

    // Check whether the file opened successfully
    if (!fuelFile)
    {
        cout << "Fuel file could not be opened.";
        return 1;
    }

    string day;
    double liters;

    cout << "Enter day: ";
    cin >> day;

    cout << "Enter fuel used (liters): ";
    cin >> liters;

    // Save the fuel record in the file
    fuelFile << day << " " << liters << endl;

    fuelFile.close();

    cout << "Fuel record saved successfully.";

    return 0;
}
