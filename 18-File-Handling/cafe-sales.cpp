#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
using namespace std;

int main()
{
    ifstream salesFile;
    salesFile.open("cafe_sales.txt", ios::in);

    if (!salesFile)
    {
        cout << "Sales file could not be opened.";
        return 1;
    }

    char line[50];
    char *item;
    char *priceText;
    double total = 0;

    cout << "===== CAFE SALES =====\n";

    while (salesFile.getline(line, 50))
    {
        // Separate item name and price
        item = strtok(line, " ");
        priceText = strtok(NULL, " ");

        // Convert price from text to a number
        double price = atof(priceText);

        cout << item << " - Rs. " << price << endl;
        total += price;
    }

    cout << "----------------------\n";
    cout << "Total Sales = Rs. " << total << endl;

    salesFile.close();

    return 0;
}
