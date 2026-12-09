// One Player slots
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int loadBalance(void);
void saveBalance(int balance);

int main(void) {
    // random number generator
    srand(time(NULL));
    int balance = loadBalance();
    int bet = 0;

    printf(" SLOT MACHINE \n");
    printf("Starting Balance: $%d\n", balance);
    printf("Enter your bet: ");
    scanf_s("%d", &bet);

    // Check if bet is valid using if-else
    if (bet <= 0) {
        printf("Invalid bet! Bet must be greater than $0.\n");
    }
    else if (bet > balance) {
        printf("Invalid bet! You do not have enough money.\n");
    }
    else {
        // Deduct bet from balance
        balance = balance - bet;

        // Spin 3 numbers (1 to 7)
        int s1 = (rand() % 7) + 1;
        int s2 = (rand() % 7) + 1;
        int s3 = (rand() % 7) + 1;

        printf("\nResult: [ %d ] [ %d ] [ %d ]\n", s1, s2, s3);

        // Determine payout using basic if-else
        if (s1 == 7 && s2 == 7 && s3 == 7) {
            printf("JACKPOT! Three 7s!\n");
            balance = balance + (bet * 10);
        }
        else if (s1 == s2 && s2 == s3) {
            printf("WINNER! Three matching numbers!\n");
            balance = balance + (bet * 5);
        }
        else if (s1 == s2 || s1 == s3 || s2 == s3) {
            printf("WINNER! Two matching numbers!\n");
            balance = balance + (bet * 2);
        }
        else {
            printf("Sorry, you lose.\n");
        }

        printf("New Balance: $%d\n", balance);
    }

    saveBalance(balance);
    return 0;
}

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
