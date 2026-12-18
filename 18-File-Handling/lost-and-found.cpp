#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    ifstream lostFile;
    lostFile.open("lost_found.txt", ios::in);

    if (!lostFile)
    {
        cout << "Lost & found file could not be opened.";
        return 1;
    }

    char item[100];
    int count = 0;

    cout << "===== LOST & FOUND =====\n";

    while (!lostFile.eof())
    {
        lostFile.getline(item, 100);

        // Process the line only if something was read
        if (lostFile)
        {
            cout << ++count << ". " << item << endl;
        }
    }

    cout << "------------------------\n";
    cout << "Total Items = " << count << endl;

    lostFile.close();

    return 0;
}
