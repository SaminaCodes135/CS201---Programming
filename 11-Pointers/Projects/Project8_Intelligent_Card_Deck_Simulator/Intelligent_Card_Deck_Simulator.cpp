#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <cctype>
using namespace std;

// ------------------------------------------------------------
// Constants
// ------------------------------------------------------------
const int SUITS = 4;
const int RANKS = 13;
const int TOTAL_CARDS = 52;
const int PLAYERS = 4;
const int CARDS_PER_PLAYER = 5;
const int EMPTY = 0;

// ------------------------------------------------------------
// Function: myStrcpy
// Purpose : Safely copy one C-string into another.
// ------------------------------------------------------------
char* myStrcpy(char* destination, const char* source, int capacity)
{
    if (destination == nullptr || source == nullptr || capacity <= 0)
    {
        return nullptr;
    }

    int index = 0;
    while (index < capacity - 1 && source[index] != '\0')
    {
        destination[index] = source[index];
        index++;
    }
    destination[index] = '\0';
    return destination;
}

// ------------------------------------------------------------
// Function: myStrlen
// Purpose : Find the length of a C-string.
// ------------------------------------------------------------
int myStrlen(const char* text)
{
    if (text == nullptr)
    {
        return 0;
    }

    int length = 0;
    while (text[length] != '\0')
    {
        length++;
    }
    return length;
}

// ------------------------------------------------------------
// Function: initializeDeck
// Purpose : Fill the 2D deck array with EMPTY values.
// ------------------------------------------------------------
void initializeDeck(int deck[SUITS][RANKS])
{
    for (int row = 0; row < SUITS; row++)
    {
        for (int column = 0; column < RANKS; column++)
        {
            deck[row][column] = EMPTY;
        }
    }
}

// ------------------------------------------------------------
// Function: isEmptyPosition
// Purpose : Check whether a position in the deck is empty.
// ------------------------------------------------------------
bool isEmptyPosition(int deck[SUITS][RANKS], int row, int column)
{
    return deck[row][column] == EMPTY;
}

// ------------------------------------------------------------
// Function: generateRandomCard
// Purpose : Generate a random suit and rank position.
// ------------------------------------------------------------
void generateRandomCard(int& row, int& column)
{
    row = rand() % SUITS;
    column = rand() % RANKS;
}

// ------------------------------------------------------------
// Function: fillDeckRandomly
// Purpose : Randomly place all 52 cards into the 2D array.
// ------------------------------------------------------------
void fillDeckRandomly(int deck[SUITS][RANKS])
{
    int cardsPlaced = 0;
    while (cardsPlaced < TOTAL_CARDS)
    {
        int row;
        int column;
        generateRandomCard(row, column);
        if (isEmptyPosition(deck, row, column))
        {
            deck[row][column] = cardsPlaced + 1;
            cardsPlaced++;
        }
    }
}

// ------------------------------------------------------------
// Function: displayDeckNumbers
// Purpose : Display the numerical arrangement of the deck.
// ------------------------------------------------------------
void displayDeckNumbers(int deck[SUITS][RANKS])
{
    cout << "\n========== DECK ARRANGEMENT ==========\n\n";
    cout << setw(10) << " ";
    for (int column = 0; column < RANKS; column++)
    {
        cout << setw(4) << column + 1;
    }
    cout << "\n";

    for (int row = 0; row < SUITS; row++)
    {
        cout << "Suit " << row + 1 << " ";
        for (int column = 0; column < RANKS; column++)
        {
            cout << setw(4) << deck[row][column];
        }
        cout << "\n";
    }
}

// ------------------------------------------------------------
// Function: displayCardName
// Purpose : Convert a suit/rank position into a readable card.
// ------------------------------------------------------------
void displayCardName(int row, int column,
                     const char* suitNames[],
                     const char* rankNames[])
{
    cout << rankNames[column] << " of " << suitNames[row];
}

// ------------------------------------------------------------
// Function: displayAllCards
// Purpose : Display all cards in the deck in defined order.
// ------------------------------------------------------------
void displayAllCards(int deck[SUITS][RANKS],
                     const char* suitNames[],
                     const char* rankNames[])
{
    cout << "\n========== ALL CARDS ==========\n\n";
    for (int row = 0; row < SUITS; row++)
    {
        for (int column = 0; column < RANKS; column++)
        {
            cout << setw(2) << deck[row][column] << " - ";
            displayCardName(row, column, suitNames, rankNames);
            cout << "\n";
        }
    }
}

// ------------------------------------------------------------
// Function: findCardPosition
// Purpose : Find the row and column of a card number.
// ------------------------------------------------------------
bool findCardPosition(int deck[SUITS][RANKS], int cardNumber,
                      int& foundRow, int& foundColumn)
{
    for (int row = 0; row < SUITS; row++)
    {
        for (int column = 0; column < RANKS; column++)
        {
            if (deck[row][column] == cardNumber)
            {
                foundRow = row;
                foundColumn = column;
                return true;
            }
        }
    }
    return false;
}

// ------------------------------------------------------------
// Function: dealCards
// Purpose : Deal cards to players by searching card numbers.
// ------------------------------------------------------------
void dealCards(int deck[SUITS][RANKS],
               int playerCards[PLAYERS][CARDS_PER_PLAYER])
{
    int nextCardNumber = 1;
    for (int player = 0; player < PLAYERS; player++)
    {
        for (int card = 0; card < CARDS_PER_PLAYER; card++)
        {
            int row;
            int column;
            if (findCardPosition(deck, nextCardNumber, row, column))
            {
                playerCards[player][card] = nextCardNumber;
                nextCardNumber++;
            }
        }
    }
}

// ------------------------------------------------------------
// Function: displayPlayerCards
// Purpose : Display cards received by every player.
// ------------------------------------------------------------
void displayPlayerCards(int playerCards[PLAYERS][CARDS_PER_PLAYER],
                        int deck[SUITS][RANKS],
                        const char* suitNames[],
                        const char* rankNames[])
{
    cout << "\n========== PLAYER CARDS ==========\n";
    for (int player = 0; player < PLAYERS; player++)
    {
        cout << "\nPlayer " << player + 1 << ":\n";
        for (int card = 0; card < CARDS_PER_PLAYER; card++)
        {
            int cardNumber = playerCards[player][card];
            int row;
            int column;
            if (findCardPosition(deck, cardNumber, row, column))
            {
                cout << " Card " << card + 1 << ": ";
                displayCardName(row, column, suitNames, rankNames);
                cout << " [" << cardNumber << "]\n";
            }
        }
    }
}

// ------------------------------------------------------------
// Function: countRemainingCards
// Purpose : Count cards that were not dealt.
// ------------------------------------------------------------
int countRemainingCards(int playerCards[PLAYERS][CARDS_PER_PLAYER])
{
    int dealtCards = 0;
    for (int player = 0; player < PLAYERS; player++)
    {
        for (int card = 0; card < CARDS_PER_PLAYER; card++)
        {
            if (playerCards[player][card] != EMPTY)
            {
                dealtCards++;
            }
        }
    }
    return TOTAL_CARDS - dealtCards;
}

// ------------------------------------------------------------
// Function: displayRemainingCards
// Purpose : Display cards that were not dealt.
// ------------------------------------------------------------
void displayRemainingCards(int deck[SUITS][RANKS],
                           int playerCards[PLAYERS][CARDS_PER_PLAYER],
                           const char* suitNames[],
                           const char* rankNames[])
{
    cout << "\n========== REMAINING CARDS ==========\n\n";
    bool foundRemainingCard = false;

    for (int row = 0; row < SUITS; row++)
    {
        for (int column = 0; column < RANKS; column++)
        {
            int currentCard = deck[row][column];
            bool alreadyDealt = false;
            for (int player = 0; player < PLAYERS; player++)
            {
                for (int card = 0; card < CARDS_PER_PLAYER; card++)
                {
                    if (playerCards[player][card] == currentCard)
                    {
                        alreadyDealt = true;
                    }
                }
            }
            if (!alreadyDealt)
            {
                foundRemainingCard = true;
                cout << currentCard << " - ";
                displayCardName(row, column, suitNames, rankNames);
                cout << "\n";
            }
        }
    }

    if (!foundRemainingCard)
    {
        cout << "No cards are remaining.\n";
    }
}

// ------------------------------------------------------------
// Function: showPointerLearning
// Purpose : Demonstrate pointer arithmetic with a 2D array.
// ------------------------------------------------------------
void showPointerLearning(int deck[SUITS][RANKS])
{
    cout << "\n========== POINTER-TO-ARRAY DEMO ==========\n\n";

    int (*rowPointer)[RANKS] = deck;

    cout << "First card using normal indexing: " << deck[0][0] << "\n";
    cout << "First card using pointer notation: "
         << *(*(rowPointer + 0) + 0) << "\n";
    cout << "Second row, third column using pointer notation: "
         << *(*(rowPointer + 1) + 2) << "\n";
    cout << "\nExplanation:\n";
    cout << "rowPointer + 1 moves to the next row.\n";
    cout << "*(rowPointer + 1) accesses that row.\n";
    cout << "+ 2 moves to the third column.\n";
    cout << "The final * obtains the actual card number.\n";
}

// ------------------------------------------------------------
// Function: showDereferencingLearning
// Purpose : Demonstrate single and double dereferencing.
// ------------------------------------------------------------
void showDereferencingLearning()
{
    cout << "\n========== DEREFERENCING DEMO ==========\n\n";

    int cardNumber = 25;
    int* pointer = &cardNumber;
    int** doublePointer = &pointer;

    cout << "Original value: " << cardNumber << "\n";
    cout << "Using single dereferencing (*pointer): "
         << *pointer << "\n";
    cout << "Using double dereferencing (**doublePointer): "
         << **doublePointer << "\n";
}

// ------------------------------------------------------------
// Function: showStringLearning
// Purpose : Demonstrate custom C-string functions.
// ------------------------------------------------------------
void showStringLearning()
{
    cout << "\n========== C-STRING DEMO ==========\n\n";

    char original[] = "Smart Card Deck";
    char copiedText[50];
    char* result = myStrcpy(copiedText, original, sizeof(copiedText));

    if (result == nullptr)
    {
        cout << "String copying failed.\n";
        return;
    }

    cout << "Original string: " << original << "\n";
    cout << "Copied string: " << copiedText << "\n";
    cout << "Length of copied string: " << myStrlen(copiedText) << "\n";
    cout << "Returned pointer from myStrcpy: " << result << "\n";
}

// ------------------------------------------------------------
// Function: showRandomLearning
// Purpose : Explain random row/column generation.
// ------------------------------------------------------------
void showRandomLearning()
{
    cout << "\n========== RANDOM CARD DEMO ==========\n\n";

    int row;
    int column;
    generateRandomCard(row, column);

    cout << "Random row: " << row << "\n";
    cout << "Random column: " << column << "\n";
    cout << "\nFormula used:\n";
    cout << "row = rand() % 4\n";
    cout << "column = rand() % 13\n";
    cout << "\nThis produces a valid position inside the\n";
    cout << "4 x 13 card deck.\n";
}

// ------------------------------------------------------------
// Function: displayLearningMode
// Purpose : Display educational information.
// ------------------------------------------------------------
void displayLearningMode(int deck[SUITS][RANKS])
{
    cout << "\n=================================================\n";
    cout << " CARD DECK - LEARNING MODE\n";
    cout << "=================================================\n";

    showPointerLearning(deck);
    showDereferencingLearning();
    showStringLearning();
    showRandomLearning();

    cout << "\n========== 2D ARRAY INFORMATION ==========\n\n";
    cout << "Rows (suits): " << SUITS << "\n";
    cout << "Columns (ranks): " << RANKS << "\n";
    cout << "Total cards: " << TOTAL_CARDS << "\n";
    cout << "\nThis project demonstrates:\n";
    cout << "- Two-dimensional arrays\n";
    cout << "- Row and column movement\n";
    cout << "- Pointer-to-array\n";
    cout << "- Pointer arithmetic\n";
    cout << "- Single dereferencing\n";
    cout << "- Double dereferencing\n";
    cout << "- Empty-space detection\n";
    cout << "- Random number generation\n";
    cout << "- C-string handling\n";
    cout << "- User-defined functions\n";
    cout << "- Array of character pointers\n";
}

// ------------------------------------------------------------
// Function: displayNormalMode
// Purpose : Display the final useful card-deck results.
// ------------------------------------------------------------
void displayNormalMode(int deck[SUITS][RANKS],
                       int playerCards[PLAYERS][CARDS_PER_PLAYER],
                       const char* suitNames[],
                       const char* rankNames[])
{
    cout << "\n=================================================\n";
    cout << " INTELLIGENT CARD DECK SIMULATOR\n";
    cout << "=================================================\n";
    cout << "\nTotal cards in deck: " << TOTAL_CARDS;
    cout << "\nNumber of players: " << PLAYERS;
    cout << "\nCards per player: " << CARDS_PER_PLAYER;

    displayPlayerCards(playerCards, deck, suitNames, rankNames);
    displayRemainingCards(deck, playerCards, suitNames, rankNames);

    cout << "\nCards remaining: " << countRemainingCards(playerCards)
         << "\n";
    cout << "\n=============================================\n";
    cout << "Card distribution completed successfully.\n";
    cout << "=============================================\n";
}

// ------------------------------------------------------------
// MAIN FUNCTION
// ------------------------------------------------------------
int main(int argc, char* argv[])
{
    // Validate the number of command-line arguments.
    if (argc > 2)
    {
        cout << "Too many command-line arguments.\n";
        cout << "Use: program normal OR program learning\n";
        return 1;
    }

    // Seed random number generator.
    srand(static_cast<unsigned int>(time(0)));

    // Suit and rank names are stored using arrays of pointers.
    const char* suitNames[SUITS] = {
        "Hearts", "Diamonds", "Clubs", "Spades"};

    const char* rankNames[RANKS] = {
        "Ace", "2", "3", "4", "5", "6", "7",
        "8", "9", "10", "Jack", "Queen", "King"};

    // Default mode.
    const char* mode = "normal";

    // Declare modeCopy in main scope to maintain its lifetime.
    char modeCopy[20] = "";

    // Check command-line argument.
    if (argc == 2)
    {
        // Safely copy the command-line argument.
        if (myStrcpy(modeCopy, argv[1], sizeof(modeCopy)) == nullptr ||
            myStrlen(argv[1]) >= static_cast<int>(sizeof(modeCopy)))
        {
            cout << "Invalid mode length.\n";
            cout << "Use: normal or learning\n";
            return 1;
        }

        // Convert command-line mode to lowercase.
        for (int i = 0; modeCopy[i] != '\0'; i++)
        {
            modeCopy[i] = static_cast<char>(
                tolower(static_cast<unsigned char>(modeCopy[i])));
        }
        mode = modeCopy;

        // Validate the selected mode.
        if (strcmp(mode, "learning") != 0 &&
            strcmp(mode, "normal") != 0)
        {
            cout << "Invalid mode.\n";
            cout << "Use: normal or learning\n";
            return 1;
        }

        // Run learning mode separately.
        if (strcmp(mode, "learning") == 0)
        {
            int deck[SUITS][RANKS];
            initializeDeck(deck);
            fillDeckRandomly(deck);
            displayLearningMode(deck);
            return 0;
        }
    }

    // --------------------------------------------------------
    // Normal mode
    // --------------------------------------------------------
    int deck[SUITS][RANKS];
    int playerCards[PLAYERS][CARDS_PER_PLAYER];

    // Initialize player cards as empty.
    for (int player = 0; player < PLAYERS; player++)
    {
        for (int card = 0; card < CARDS_PER_PLAYER; card++)
        {
            playerCards[player][card] = EMPTY;
        }
    }

    // Prepare and randomly fill the deck.
    initializeDeck(deck);
    fillDeckRandomly(deck);

    // Deal cards.
    dealCards(deck, playerCards);

    // Display results.
    displayNormalMode(deck, playerCards, suitNames, rankNames);
    return 0;
}
