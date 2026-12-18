#include <iostream>
#include <iomanip>
#include <cctype>
#include <climits>
#include <cstring>
using namespace std;

// ==================================================
// CONSTANTS
// ==================================================
const int ZONES = 4;
const int READINGS = 3;
const int MORNING = 0;
const int AFTERNOON = 1;
const int EVENING = 2;

// ==================================================
// CUSTOM STRING FUNCTIONS
// ==================================================

// Returns the length of a C-style string.
int myStrlen(const char* text)
{
    int length = 0;
    while (text[length] != '\0')
    {
        length++;
    }
    return length;
}

// Copies source into destination.
char* myStrcpy(char* destination, const char* source, int capacity)
{
    if (destination == nullptr || source == nullptr || capacity <= 0)
    {
        return nullptr;
    }

    char* originalDestination = destination;
    int i = 0;
    while (i < capacity - 1 && source[i] != '\0')
    {
        destination[i] = source[i];
        i++;
    }
    destination[i] = '\0';

    // Like standard strcpy(), return destination pointer.
    return originalDestination;
}

// Compares two C-style strings.
int myStrcmp(const char* first, const char* second)
{
    while (*first == *second && *first != '\0')
    {
        first++;
        second++;
    }
    return static_cast<unsigned char>(*first) -
           static_cast<unsigned char>(*second);
}

// Finds the first occurrence of a character.
char* myStrchr(const char* text, char target)
{
    while (*text != '\0')
    {
        if (*text == target)
        {
            return const_cast<char*>(text);
        }
        text++;
    }
    if (target == '\0')
    {
        return const_cast<char*>(text);
    }
    return nullptr;
}

// Finds a substring inside another string.
char* myStrstr(const char* text, const char* search)
{
    if (*search == '\0')
    {
        return const_cast<char*>(text);
    }

    while (*text != '\0')
    {
        const char* first = text;
        const char* second = search;
        while (*first != '\0' && *second != '\0' && *first == *second)
        {
            first++;
            second++;
        }
        if (*second == '\0')
        {
            return const_cast<char*>(text);
        }
        text++;
    }
    return nullptr;
}

// ==================================================
// CUSTOM ATOI FUNCTION
// ==================================================

// Converts a numeric character string into an integer.
bool myAtoi(const char* text, int& result)
{
    if (text == nullptr || *text == '\0')
    {
        return false;
    }

    int sign = 1;
    if (*text == '+' || *text == '-')
    {
        if (*text == '-')
        {
            sign = -1;
        }
        text++;
    }
    if (*text == '\0')
    {
        return false;
    }

    long long number = 0;
    long long limit;
    if (sign == -1)
    {
        limit = static_cast<long long>(INT_MAX) + 1;
    }
    else
    {
        limit = INT_MAX;
    }

    while (*text != '\0')
    {
        if (!isdigit(static_cast<unsigned char>(*text)))
        {
            return false;
        }
        int digit = *text - '0';

        // Check overflow before multiplication.
        if (number > (limit - digit) / 10)
        {
            return false;
        }
        number = number * 10 + digit;
        text++;
    }

    if (sign == -1)
    {
        number = -number;
    }
    result = static_cast<int>(number);
    return true;
}

// ==================================================
// CUSTOM ATOF FUNCTION
// ==================================================

// Converts a decimal character string into double.
bool myAtof(const char* text, double& result)
{
    if (text == nullptr || *text == '\0')
    {
        return false;
    }

    int sign = 1;
    if (*text == '+' || *text == '-')
    {
        if (*text == '-')
        {
            sign = -1;
        }
        text++;
    }
    if (*text == '\0')
    {
        return false;
    }

    double number = 0.0;
    double decimalPlace = 0.1;
    bool decimalFound = false;
    bool digitFound = false;

    while (*text != '\0')
    {
        if (*text == '.' && !decimalFound)
        {
            decimalFound = true;
        }
        else if (isdigit(static_cast<unsigned char>(*text)))
        {
            int digit = *text - '0';
            digitFound = true;
            if (!decimalFound)
            {
                number = number * 10 + digit;
            }
            else
            {
                number += digit * decimalPlace;
                decimalPlace *= 0.1;
            }
        }
        else
        {
            return false;
        }
        text++;
    }

    if (!digitFound)
    {
        return false;
    }
    result = sign * number;
    return true;
}

// ==================================================
// CHARACTER HANDLING
// ==================================================
void convertToUpper(char* text)
{
    while (*text != '\0')
    {
        *text = static_cast<char>(
            toupper(static_cast<unsigned char>(*text)));
        text++;
    }
}

// ==================================================
// GREENHOUSE ANALYSIS
// ==================================================

// Determines whether irrigation is recommended.
bool needsWater(double soilMoisture)
{
    return soilMoisture < 40.0;
}

// Determines temperature condition.
const char* temperatureStatus(double temperature)
{
    if (temperature < 18.0)
    {
        return "LOW";
    }
    if (temperature <= 30.0)
    {
        return "OPTIMAL";
    }
    return "HIGH";
}

// Determines moisture condition.
const char* moistureStatus(double moisture)
{
    if (moisture < 40.0)
    {
        return "DRY";
    }
    if (moisture <= 70.0)
    {
        return "NORMAL";
    }
    return "WET";
}

// ==================================================
// NORMAL MODE
// ==================================================
void displayNormalMode(const char* zoneNames[],
                       const char* readingNames[],
                       double temperature[][READINGS],
                       double moisture[])
{
    cout << "\n";
    cout << "====================================================\n";
    cout << " SMART GREENHOUSE MONITORING SYSTEM\n";
    cout << "====================================================\n";
    cout << fixed << setprecision(1);
    cout << "\nGREENHOUSE SENSOR REPORT\n";
    cout << "----------------------------------------------------\n";

    for (int zone = 0; zone < ZONES; zone++)
    {
        cout << "\nZone: " << zoneNames[zone] << "\n";
        cout << "Temperature readings:\n";
        for (int reading = 0; reading < READINGS; reading++)
        {
            cout << " " << readingNames[reading] << ": "
                 << temperature[zone][reading] << " C\n";
        }
        cout << "Soil moisture: " << moisture[zone] << "%\n";

        double average = (temperature[zone][MORNING] +
                          temperature[zone][AFTERNOON] +
                          temperature[zone][EVENING]) / READINGS;
        cout << "Average temperature: " << average << " C\n";
        cout << "Temperature status: " << temperatureStatus(average) << "\n";
        cout << "Soil status: " << moistureStatus(moisture[zone]) << "\n";
        if (needsWater(moisture[zone]))
        {
            cout << "Action: IRRIGATION REQUIRED\n";
        }
        else
        {
            cout << "Action: No irrigation required\n";
        }
    }

    // Find the hottest zone.
    int hottestZone = 0;
    double hottestAverage =
        (temperature[0][0] + temperature[0][1] + temperature[0][2]) / READINGS;
    for (int zone = 1; zone < ZONES; zone++)
    {
        double average =
            (temperature[zone][0] + temperature[zone][1] +
             temperature[zone][2]) / READINGS;
        if (average > hottestAverage)
        {
            hottestAverage = average;
            hottestZone = zone;
        }
    }
    cout << "\n----------------------------------------------------\n";
    cout << "HOTTEST ZONE\n";
    cout << zoneNames[hottestZone] << " (" << hottestAverage << " C)\n";

    // Find driest zone.
    int driestZone = 0;
    for (int zone = 1; zone < ZONES; zone++)
    {
        if (moisture[zone] < moisture[driestZone])
        {
            driestZone = zone;
        }
    }
    cout << "\nDRIEST ZONE\n";
    cout << zoneNames[driestZone] << " (" << moisture[driestZone]
         << "% moisture)\n";
    cout << "\n====================================================\n";
}

// ==================================================
// LEARNING MODE:
// POINTER-TO-ARRAY AND POINTER ARITHMETIC
// ==================================================
void showPointerLearning(double temperature[][READINGS])
{
    cout << "\n";
    cout << "========== POINTER LEARNING ==========\n";

    // Pointer to an array of READINGS doubles.
    double (*rowPointer)[READINGS] = temperature;

    cout << "\nPointer-to-array demonstration:\n";
    cout << "First zone first reading: " << temperature[0][0] << "\n";
    cout << "Same value using pointer notation: "
         << *(*(rowPointer + 0) + 0) << "\n";
    cout << "\nSecond zone second reading: " << temperature[1][1] << "\n";
    cout << "Same value using pointer notation: "
         << *(*(rowPointer + 1) + 1) << "\n";
    cout << "\nPointer movement example:\n";
    cout << "rowPointer + 0 points to Zone 1\n";
    cout << "rowPointer + 1 points to Zone 2\n";
    cout << "rowPointer + 2 points to Zone 3\n";
    cout << "\nThis demonstrates:\n";
    cout << "array[i][j]\n";
    cout << " = *(*(array + i) + j)\n";
}

// ==================================================
// LEARNING MODE:
// SINGLE AND DOUBLE DEREFERENCING
// ==================================================
void showDereferencingLearning()
{
    cout << "\n";
    cout << "========== DEREFERENCING ==========\n";

    int value = 250;
    int* pointer = &value;
    int** doublePointer = &pointer;

    cout << "\nOriginal value: " << value << "\n";
    cout << "Single dereferencing (*pointer): " << *pointer << "\n";
    cout << "Double dereferencing (**doublePointer): "
         << **doublePointer << "\n";
    cout << "\nAddress stored in pointer: " << pointer << "\n";
    cout << "Address stored in doublePointer: " << doublePointer << "\n";
}

// ==================================================
// LEARNING MODE:
// CUSTOM STRING FUNCTIONS
// ==================================================
void showStringLearning()
{
    cout << "\n";
    cout << "========== STRING LEARNING ==========\n";

    char original[80];
    char copied[80];
    myStrcpy(original, "Greenhouse Monitoring", 80);
    char* returnedPointer = myStrcpy(copied, original, 80);

    cout << "\nOriginal string: " << original << "\n";
    cout << "Copied string: " << copied << "\n";
    cout << "Length: " << myStrlen(original) << "\n";
    cout << "strcmp result: " << myStrcmp(original, copied) << "\n";
    cout << "Returned pointer contains: " << returnedPointer << "\n";

    cout << "\nSearching for character 'M': ";
    if (myStrchr(original, 'M') != nullptr)
    {
        cout << "Found\n";
    }
    else
    {
        cout << "Not found\n";
    }

    cout << "Searching for word 'Monitor': ";
    if (myStrstr(original, "Monitor") != nullptr)
    {
        cout << "Found\n";
    }
    else
    {
        cout << "Not found\n";
    }

    char upperText[80];
    myStrcpy(upperText, original, 80);
    convertToUpper(upperText);
    cout << "\nUppercase version: " << upperText << "\n";
}

// ==================================================
// LEARNING MODE:
// ATOI AND ATOF
// ==================================================
void showConversionLearning()
{
    cout << "\n";
    cout << "========== NUMERIC CONVERSION ==========\n";

    const char integerText[] = "85";
    const char decimalText[] = "27.5";
    int integerValue;
    double decimalValue;

    if (myAtoi(integerText, integerValue))
    {
        cout << "\nString: " << integerText << "\n";
        cout << "Converted integer: " << integerValue << "\n";
    }
    if (myAtof(decimalText, decimalValue))
    {
        cout << "\nString: " << decimalText << "\n";
        cout << "Converted double: " << decimalValue << "\n";
    }
}

// ==================================================
// LEARNING MODE:
// COMMAND-LINE ARGUMENTS
// ==================================================
void showCommandLineLearning(int argc, char* argv[])
{
    cout << "\n";
    cout << "========== COMMAND-LINE ARGUMENTS ==========\n";
    cout << "argc = " << argc << "\n";
    for (int i = 0; i < argc; i++)
    {
        cout << "argv[" << i << "] = " << argv[i] << "\n";
    }

    // argv is an array of char pointers.
    // Therefore argv can be treated as char**.
    char** argumentPointer = argv;
    if (argc > 1)
    {
        cout << "\nSingle dereferencing:\n";
        cout << "*(argumentPointer + 1) = "
             << *(argumentPointer + 1) << "\n";
        cout << "\nDouble dereferencing:\n";
        cout << "**(argumentPointer + 1) = "
             << **(argumentPointer + 1) << "\n";
    }
}

// ==================================================
// LEARNING MODE:
// DYNAMIC 2D ARRAY USING POINTER-TO-POINTER
// ==================================================
void showDynamicArrayLearning()
{
    cout << "\n";
    cout << "========== DYNAMIC 2D ARRAY ==========\n";

    // Create an array of row pointers.
    int** dynamicData = new int*[ZONES];

    // Create each row.
    for (int zone = 0; zone < ZONES; zone++)
    {
        dynamicData[zone] = new int[READINGS];
    }

    // Store sample values.
    for (int zone = 0; zone < ZONES; zone++)
    {
        for (int reading = 0; reading < READINGS; reading++)
        {
            dynamicData[zone][reading] = (zone + 1) * 10 + reading;
        }
    }

    cout << "\nDynamic 2D array values:\n";
    for (int zone = 0; zone < ZONES; zone++)
    {
        for (int reading = 0; reading < READINGS; reading++)
        {
            cout << dynamicData[zone][reading] << " ";
        }
        cout << "\n";
    }

    // Release each row.
    for (int zone = 0; zone < ZONES; zone++)
    {
        delete[] dynamicData[zone];
    }

    // Release the outer array.
    delete[] dynamicData;
    cout << "\nDynamic memory released successfully.\n";
}

// ==================================================
// LEARNING MODE
// ==================================================
void displayLearningMode(int argc, char* argv[],
                         const char* zoneNames[],
                         const char* readingNames[],
                         double temperature[][READINGS],
                         double moisture[])
{
    cout << "\n";
    cout << "\n";
    cout << " SMART GREENHOUSE - LEARNING MODE\n";
    cout << "\n";
    showCommandLineLearning(argc, argv);
    showDereferencingLearning();
    showPointerLearning(temperature);
    showStringLearning();
    showConversionLearning();
    showDynamicArrayLearning();
    cout << "\n========== FINAL GREENHOUSE REPORT ==========\n";

    // Reuse the main application report.
    displayNormalMode(zoneNames, readingNames, temperature, moisture);
}

// ==================================================
// MAIN FUNCTION
// ==================================================
int main(int argc, char* argv[])
{
    const char* zoneNames[ZONES] = {
        "Tomato Zone", "Cucumber Zone", "Pepper Zone", "Herb Zone"};

    const char* readingNames[READINGS] = {
        "Morning", "Afternoon", "Evening"};

    double temperature[ZONES][READINGS] = {
        {22.5, 28.0, 24.5},
        {20.0, 27.5, 23.0},
        {24.0, 32.0, 29.0},
        {19.5, 25.0, 22.0}};

    double moisture[ZONES] = {55.0, 35.0, 42.0, 68.0};

    const char* mode = "normal";

    if (argc > 2)
    {
        cout << "Invalid number of arguments.\n";
        cout << "Usage:\n";
        cout << " greenhouse normal\n";
        cout << " greenhouse learning\n";
        return 1;
    }
    if (argc == 2)
    {
        mode = argv[1];
    }

    if (myStrcmp(mode, "normal") != 0 &&
        myStrcmp(mode, "learning") != 0)
    {
        cout << "Invalid mode.\n";
        cout << "Use normal or learning.\n";
        return 1;
    }

    if (myStrcmp(mode, "normal") == 0)
    {
        displayNormalMode(zoneNames, readingNames, temperature, moisture);
    }
    else
    {
        displayLearningMode(argc, argv, zoneNames, readingNames,
                            temperature, moisture);
    }
    return 0;
}
