#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main()
{
    ofstream logFile;

    // Open the file in append mode
    logFile.open("study_log.txt", ios::app);

    if (!logFile)
    {
        cout << "Study log could not be opened.";
        return 1;
    }

    string subject;
    int minutes;

    cout << "Enter subject: ";
    cin >> subject;

    cout << "Enter study time (minutes): ";
    cin >> minutes;

    // Add the new session without deleting old records
    logFile << subject << " " << minutes << endl;

    logFile.close();

    // Open the same file for reading
    ifstream readFile;
    readFile.open("study_log.txt", ios::in);

    if (!readFile)
    {
        cout << "Study log could not be read.";
        return 1;
    }

    int totalMinutes = 0;

    cout << "\n===== STUDY LOG =====\n";

    while (!readFile.eof())
    {
        readFile >> subject >> minutes;

        // Process only a successful read
        if (readFile)
        {
            cout << subject << " - "
                 << minutes << " minutes" << endl;

            totalMinutes += minutes;
        }
    }

    cout << "---------------------\n";
    cout << "Total Study Time = "
         << totalMinutes << " minutes" << endl;

    readFile.close();

    return 0;
}
