#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    ifstream weatherFile;
    weatherFile.open("weather.txt", ios::in);

    // Check whether the weather file opened
    if (!weatherFile)
    {
        cout << "Weather file could not be opened.";
        return 1;
    }

    char report[100];

    cout << "===== WEATHER REPORT =====\n";

    // Read one complete line at a time
    while (weatherFile.getline(report, 100))
    {
        cout << report << endl;
    }

    weatherFile.close();

    return 0;
}
