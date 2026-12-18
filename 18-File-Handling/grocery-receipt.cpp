#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main()
{
    ifstream groceryFile;
    groceryFile.open("grocery.txt");

    // Check whether the file opened successfully
    if (!groceryFile)
    {
        cout << "Grocery file could not be opened.";
        return 1;
    }

    string item;
    double price;
    double total = 0;

    cout << "===== GROCERY RECEIPT =====\n";

    // Read item name and price until the file ends
    while (groceryFile >> item >> price)
    {
        cout << item << " - Rs. " << price << endl;
        total += price;
    }

    cout << "---------------------------\n";
    cout << "Total = Rs. " << total << endl;

    groceryFile.close();

    return 0;
}
