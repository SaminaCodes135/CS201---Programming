#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    ifstream inputFile;
    ofstream backupFile;

    // Open the original file for reading
    inputFile.open("contacts.txt", ios::in);

    // Open the backup file for writing
    backupFile.open("contacts_backup.txt", ios::out);

    if (!inputFile || !backupFile)
    {
        cout << "Could not open one of the files.";
        return 1;
    }

    char ch;

    // Read and copy one character at a time
    while (inputFile.get(ch))
    {
        backupFile.put(ch);
    }

    inputFile.close();
    backupFile.close();

    cout << "Contact file backed up successfully.";

    return 0;
}
