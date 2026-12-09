// One-player Blackjack with a bankroll saved between program runs.
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DEFAULT_BALANCE 100
#define BET_AMOUNT 10
#define MAX_CARDS 12
#define BANKROLL_FILE "bankroll.txt"

typedef struct {
    int rank; // 1 = Ace, 11 = Jack, 12 = Queen, 13 = King
    int suit; // Clubs, Spades, Hearts, Diamonds
} Card;

static const char *SUITS[] = { "Clubs", "Spades", "Hearts", "Diamonds" };

static int loadBalance(void);
static int saveBalance(int balance);
static Card drawCard(void);
static int cardValue(Card card);
static int handTotal(const Card hand[], int count);
static void printCard(Card card);
static void printHand(const char *label, const Card hand[], int count, int hideFirst);
static int readChoice(const char *prompt, int minimum, int maximum, int *choice);

int main(void) {
    int balance;
    int playAgain = 1;

    srand((unsigned int)time(NULL));
    balance = loadBalance();

    while (playAgain && balance >= BET_AMOUNT) {
        Card player[MAX_CARDS];
        Card dealer[MAX_CARDS];
        int playerCount = 2;
        int dealerCount = 2;
        int choice;
        int playerTotal;
        int dealerTotal;
        int roundResult = 0; // 1 = player wins, -1 = player loses, 0 = push

        printf("\n=== BLACKJACK ===\nCurrent bankroll: $%d\nBet: $%d\n", balance, BET_AMOUNT);
        player[0] = drawCard();
        player[1] = drawCard();
        dealer[0] = drawCard();
        dealer[1] = drawCard();

        printHand("Your cards", player, playerCount, 0);
        printHand("Dealer", dealer, dealerCount, 1);

        playerTotal = handTotal(player, playerCount);
        while (playerTotal < 21) {
            if (!readChoice("Choose: 1) Hit  2) Stay: ", 1, 2, &choice)) {
                playAgain = 0;
                break;
            }
            if (choice == 2) {
                break;
            }
            if (playerCount >= MAX_CARDS) {
                break;
            }
            player[playerCount++] = drawCard();
            printf("\nYou drew: ");
            printCard(player[playerCount - 1]);
            printHand("Your cards", player, playerCount, 0);
            playerTotal = handTotal(player, playerCount);
        }

        if (!playAgain) {
            break;
        }

        if (playerTotal > 21) {
            printf("You bust with %d. You lose $%d.\n", playerTotal, BET_AMOUNT);
            roundResult = -1;
        } else {
            printf("\nDealer reveals their cards.\n");
            printHand("Dealer", dealer, dealerCount, 0);
            dealerTotal = handTotal(dealer, dealerCount);
            while (dealerTotal < 17 && dealerCount < MAX_CARDS) {
                dealer[dealerCount++] = drawCard();
                printf("Dealer draws: ");
                printCard(dealer[dealerCount - 1]);
                dealerTotal = handTotal(dealer, dealerCount);
            }
            printHand("Dealer's final hand", dealer, dealerCount, 0);
            printf("Your total: %d | Dealer total: %d\n", playerTotal, dealerTotal);

            if (dealerTotal > 21 || playerTotal > dealerTotal) {
                printf("You win $%d!\n", BET_AMOUNT);
                roundResult = 1;
            } else if (playerTotal < dealerTotal) {
                printf("You lose $%d.\n", BET_AMOUNT);
                roundResult = -1;
            } else {
                printf("Push: your bankroll is unchanged.\n");
            }
        }

        balance += roundResult * BET_AMOUNT;
        if (!saveBalance(balance)) {
            fprintf(stderr, "Warning: Could not save bankroll to %s.\n", BANKROLL_FILE);
        }
        printf("Updated bankroll: $%d (saved to %s)\n", balance, BANKROLL_FILE);

        if (balance < BET_AMOUNT) {
            printf("You need at least $%d to play another round.\n", BET_AMOUNT);
            break;
        }
        if (!readChoice("Play another round? 1) Yes  2) No: ", 1, 2, &choice) || choice == 2) {
            playAgain = 0;
        }
    }

    if (balance < BET_AMOUNT) {
        printf("Your bankroll is $%d. Add funds to bankroll.txt to play again.\n", balance);
    }
    if (!saveBalance(balance)) {
        fprintf(stderr, "Warning: Could not save bankroll to %s.\n", BANKROLL_FILE);
        return 1;
    }
    printf("Final bankroll: $%d. Thanks for playing!\n", balance);
    return 0;
}

static int loadBalance(void) {
    FILE *file = fopen(BANKROLL_FILE, "r");
    int balance;

    if (file == NULL) {
        printf("[No bankroll file found; starting with $%d]\n", DEFAULT_BALANCE);
        return DEFAULT_BALANCE;
    }
    if (fscanf(file, "%d", &balance) != 1 || balance < 0) {
        fclose(file);
        fprintf(stderr, "[Invalid bankroll file; starting with $%d]\n", DEFAULT_BALANCE);
        return DEFAULT_BALANCE;
    }
    fclose(file);
    printf("[Loaded saved bankroll: $%d]\n", balance);
    return balance;
}

static int saveBalance(int balance) {
    FILE *file = fopen(BANKROLL_FILE, "w");
    int success;

    if (file == NULL) {
        return 0;
    }
    success = fprintf(file, "%d\n", balance) >= 0;
    if (fclose(file) != 0) {
        success = 0;
    }
    return success;
}

static Card drawCard(void) {
    Card card;
    card.rank = rand() % 13 + 1;
    card.suit = rand() % 4;
    return card;
}

static int cardValue(Card card) {
    if (card.rank == 1) {
        return 11;
    }
    return card.rank > 10 ? 10 : card.rank;
}

static int handTotal(const Card hand[], int count) {
    int total = 0;
    int aces = 0;
    int i;

    for (i = 0; i < count; i++) {
        total += cardValue(hand[i]);
        if (hand[i].rank == 1) {
            aces++;
        }
    }
    while (total > 21 && aces > 0) {
        total -= 10;
        aces--;
    }
    return total;
}

static void printCard(Card card) {
    if (card.rank == 1) {
        printf("Ace");
    } else if (card.rank == 11) {
        printf("Jack");
    } else if (card.rank == 12) {
        printf("Queen");
    } else if (card.rank == 13) {
        printf("King");
    } else {
        printf("%d", card.rank);
    }
    printf(" of %s\n", SUITS[card.suit]);
}

static void printHand(const char *label, const Card hand[], int count, int hideFirst) {
    int i;
    printf("%s:\n", label);
    for (i = 0; i < count; i++) {
        if (hideFirst && i == 0) {
            printf("[Hidden card]\n");
        } else {
            printCard(hand[i]);
        }
    }
    if (!hideFirst) {
        printf("Total: %d\n", handTotal(hand, count));
    }
}

static int readChoice(const char *prompt, int minimum, int maximum, int *choice) {
    char line[128];
    char extra;

    for (;;) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 0;
        }
        if (sscanf(line, " %d %c", choice, &extra) == 1 &&
            *choice >= minimum && *choice <= maximum) {
            return 1;
        }
        printf("Enter a number from %d to %d.\n", minimum, maximum);
    }
}
