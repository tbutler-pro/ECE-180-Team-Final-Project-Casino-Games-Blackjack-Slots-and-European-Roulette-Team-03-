// Roulette Casino Game (Single Player)
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void showInstructions(void);
int loadBalance(void);
void saveBalance(int balance);
int updateHistory(int history[], int count, int newSpin);
void printHistory(int history[], int count);
int getBetType(void);
int getBetAmount(int balance);
int spinWheel(void);
char getColor(int number);
int calculateWinnings(int betType, int chosenNumber, int betAmount, int spinResult);

int main(void) {
    int balance = loadBalance();
    int history[10];
    int historyCount = 0;
    int betType;
    int betAmount;
    int spinResult;
    int netChange;
    int chosenNumber = -1;
    char playAgain = 'y';
    char color;

    srand((unsigned int)time(NULL));
    showInstructions();

    while ((playAgain == 'y' || playAgain == 'Y') && balance > 0) {
        printf("\n----------------------------------------\n");
        printf("Current Balance: $%d\n", balance);
        if (historyCount > 0) {
            printHistory(history, historyCount);
        } // Showing balance and past spins

        betType = getBetType();
        if (betType == 0) {
            break;
        }

        if (betType == 1) {
            do {
                printf("Pick a number (0 - 36): ");
                scanf_s("%d", &chosenNumber);
            } while (chosenNumber < 0 || chosenNumber > 36);
        }

        betAmount = getBetAmount(balance); // Getting bet type and bet amount from user

        printf("\nSpinning the wheel...\n");
        spinResult = spinWheel();
        color = getColor(spinResult);
        historyCount = updateHistory(history, historyCount, spinResult);

        if (color == 'R') {
            printf("The ball landed on: %d (Red)\n", spinResult);
        } else if (color == 'B') {
            printf("The ball landed on: %d (Black)\n", spinResult);
        } else {
            printf("The ball landed on: %d (Green)\n", spinResult);
        } // Spinning wheel and telling user the result

        netChange = calculateWinnings(betType, chosenNumber, betAmount, spinResult);
        balance = balance + netChange;

        if (netChange > 0) {
            printf("You won $%d!\n", netChange);
        } else {
            printf("You lost $%d.\n", -netChange);
        }

        if (balance <= 0) {
            printf("\nYou are out of money! Resetting saved balance to $100 for next time.\n");
            balance = 100;
            break;
        }

        printf("Play another round? (y/n): ");
        scanf_s(" %c", &playAgain, 1);
    } // Main game loop

    saveBalance(balance);
    printf("\nBankroll of $%d saved to bankroll.txt. Thanks for playing!\n", balance);
    return 0;
}

void showInstructions(void) {
    printf("=== WELCOME TO C CASINO ROULETTE ===\n");
    printf("Bet Types & Payouts:\n");
    printf(" 1. Single Number (0 - 36) -> Pays 35 to 1\n");
    printf(" 2. Red or Black -> Pays 1 to 1\n");
    printf(" 3. Even or Odd (0 loses) -> Pays 1 to 1\n");
    printf(" 4. Dozens (1-12, 13-24, 25-36) -> Pays 2 to 1\n");
} // This function prints the game rules and payouts

int loadBalance(void) {
    FILE* inFile = NULL;
    int savedBalance = 100;
    if (fopen_s(&inFile, "bankroll.txt", "r") == 0 && inFile != NULL) {
        fscanf_s(inFile, "%d", &savedBalance);
        fclose(inFile);
        if (savedBalance <= 0) {
            savedBalance = 100;
        }
        printf("[Loaded saved bankroll: $%d]\n", savedBalance);
    } else {
        printf("[No save file found. Starting with default $100]\n");
    }
    return savedBalance;
} // Reads the starting balance from the save file

void saveBalance(int balance) {
    FILE* outFile = NULL;
    if (fopen_s(&outFile, "bankroll.txt", "w") == 0 && outFile != NULL) {
        fprintf(outFile, "%d\n", balance);
        fclose(outFile);
    } else {
        printf("Warning: Could not save balance to file.\n");
    }
} // Saves the final balance into bankroll.txt

int updateHistory(int history[], int count, int newSpin) {
    int i;
    int limit;
    if (count < 10) {
        limit = count;
    } else {
        limit = 9;
    }
    for (i = limit; i > 0; i--) {
        history[i] = history[i - 1];
    }
    history[0] = newSpin;
    if (count < 10) {
        count++;
    }
    return count;
} // Shifts old spins down and puts the newest spin at the front

void printHistory(int history[], int count) {
    int i;
    printf("Recent Spins (Newest -> Oldest): ");
    for (i = 0; i < count; i++) {
        printf("%d(%c) ", history[i], getColor(history[i]));
    }
    printf("\n");
} // Prints the last 10 spins from the array

int getBetType(void) {
    int choice;
    do {
        printf("\nChoose your bet:\n");
        printf(" 1. Single Number\n");
        printf(" 2. Red\n");
        printf(" 3. Black\n");
        printf(" 4. Even\n");
        printf(" 5. Odd\n");
        printf(" 6. 1st Dozen (1-12)\n");
        printf(" 7. 2nd Dozen (13-24)\n");
        printf(" 8. 3rd Dozen (25-36)\n");
        printf(" 0. Cash Out & Quit\n");
        printf("Enter choice: ");
        scanf_s("%d", &choice);
    } while (choice < 0 || choice > 8);
    return choice;
} // User chooses which bet they want

int getBetAmount(int balance) {
    int amount;
    do {
        printf("Enter bet amount ($1 - $%d): $", balance);
        scanf_s("%d", &amount);
    } while (amount <= 0 || amount > balance);
    return amount;
} // User enters how much money they want to bet

int spinWheel(void) {
    return rand() % 37;
} // Picks a random number from 0 to 36

char getColor(int number) {
    if (number == 0) {
        return 'G';
    }
    if ((number >= 1 && number <= 10) || (number >= 19 && number <= 28)) {
        if (number % 2 == 0) {
            return 'B';
        } else {
            return 'R';
        }
    } else {
        if (number % 2 == 0) {
            return 'R';
        } else {
            return 'B';
        }
    }
} // Finds if the number is Red, Black, or Green

int calculateWinnings(int betType, int chosenNumber, int betAmount, int spinResult) {
    char resultColor = getColor(spinResult);
    switch (betType) {
    case 1:
        if (spinResult == chosenNumber) {
            return betAmount * 35;
        } else {
            return -betAmount;
        }
    case 2:
        if (resultColor == 'R') {
            return betAmount;
        } else {
            return -betAmount;
        }
    case 3:
        if (resultColor == 'B') {
            return betAmount;
        } else {
            return -betAmount;
        }
    case 4:
        if (spinResult != 0 && spinResult % 2 == 0) {
            return betAmount;
        } else {
            return -betAmount;
        }
    case 5:
        if (spinResult % 2 != 0) {
            return betAmount;
        } else {
            return -betAmount;
        }
    case 6:
        if (spinResult >= 1 && spinResult <= 12) {
            return betAmount * 2;
        } else {
            return -betAmount;
        }
    case 7:
        if (spinResult >= 13 && spinResult <= 24) {
            return betAmount * 2;
        } else {
            return -betAmount;
        }
    case 8:
        if (spinResult >= 25 && spinResult <= 36) {
            return betAmount * 2;
        } else {
            return -betAmount;
        }
    default:
        return 0;
    }
} // Checks if the user won or lost and returns the money change
// End of roulette code
