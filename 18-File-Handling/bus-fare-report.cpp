#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
using namespace std;

int main()
{
    ifstream fareFile;
    fareFile.open("bus_fares.txt", ios::in);

    if (!fareFile)
    {
        cout << "Fare file could not be opened.";
        return 1;
    }

    char line[50];
    char *passenger;
    char *fareText;
    int totalFare = 0;

    cout << "===== BUS FARE REPORT =====\n";

    while (fareFile.getline(line, 50))
    {
        // Separate passenger name and fare
        passenger = strtok(line, " ");
        fareText = strtok(NULL, " ");

        // Convert fare from text to an integer
        int fare = atoi(fareText);

        cout << passenger << " - Rs. " << fare << endl;
        totalFare += fare;
    }

    cout << "---------------------------\n";
    cout << "Total Fare = Rs. " << totalFare << endl;

    fareFile.close();

    return 0;
}
