#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main()
{
    ifstream stockFile;
    stockFile.open("medicine_stock.txt", ios::in);

    // Check whether the file opened successfully
    if (!stockFile)
    {
        cout << "Medicine stock file could not be opened.";
        return 1;
    }

    string medicine;
    int quantity;
    const int MIN_STOCK = 5;

    cout << "===== MEDICINE STOCK ALERT =====\n";

    // Read records until the end of the file
    while (!stockFile.eof())
    {
        stockFile >> medicine >> quantity;

        // Process only if the read was successful
        if (stockFile)
        {
            cout << medicine << " - "
                 << quantity << " units";

            if (quantity < MIN_STOCK)
                cout << "  ** LOW STOCK **";

            cout << endl;
        }
    }

    stockFile.close();

    return 0;
}
