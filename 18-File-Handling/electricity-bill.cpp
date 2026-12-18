#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main()
{
    ifstream inputFile;
    ofstream outputFile;

    inputFile.open("appliance_usage.txt", ios::in);
    outputFile.open("electricity_bill.txt", ios::out);

    // Check both files
    if (!inputFile || !outputFile)
    {
        cout << "Could not open one of the files.";
        return 1;
    }

    string appliance;
    double hours, rate, cost;
    double total = 0;

    outputFile << "===== ELECTRICITY BILL =====\n";

    // Read and process each appliance record
    while (inputFile >> appliance >> hours >> rate)
    {
        cost = hours * rate;
        total += cost;

        outputFile << appliance
                   << " - Rs. " << cost << endl;
    }

    outputFile << "----------------------------\n";
    outputFile << "Total Bill = Rs. " << total << endl;

    inputFile.close();
    outputFile.close();

    cout << "Electricity bill generated successfully.";

    return 0;
}
