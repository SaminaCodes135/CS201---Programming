#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    ifstream packageFile;
    packageFile.open("packages.txt", ios::in);

    if (!packageFile)
    {
        cout << "Package file could not be opened.";
        return 1;
    }

    char name[30];
    char city[30];
    char trackingID[30];

    cout << "===== PACKAGE LABELS =====\n";

    // Read each field until its comma
    while (packageFile.getline(name, 30, ',') &&
           packageFile.getline(city, 30, ',') &&
           packageFile.getline(trackingID, 30))
    {
        cout << "Receiver: " << name << endl;
        cout << "City: " << city << endl;
        cout << "Tracking ID: " << trackingID << endl;
        cout << "-------------------------\n";
    }

    packageFile.close();

    return 0;
}
