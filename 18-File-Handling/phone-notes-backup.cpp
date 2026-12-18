#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    ifstream sourceFile;
    ofstream backupFile;

    // Open the original notes file
    sourceFile.open("phone_notes.txt", ios::in);

    // Create the backup file
    backupFile.open("phone_notes_backup.txt", ios::out);

    if (!sourceFile || !backupFile)
    {
        cout << "Could not open one of the files.";
        return 1;
    }

    char ch;

    // Copy every character, including spaces and new lines
    while (sourceFile.get(ch))
    {
        backupFile.put(ch);
    }

    sourceFile.close();
    backupFile.close();

    cout << "Phone notes backed up successfully.";

    return 0;
}
