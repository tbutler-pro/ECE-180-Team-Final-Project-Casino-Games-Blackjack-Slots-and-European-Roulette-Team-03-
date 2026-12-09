# ECE-180-Team-Final-Project-Casino-Games-Blackjack-Slots-and-European-Roulette-Team-03-

This repository contains C implementations of casino games, including Blackjack, slots, and European roulette.

## Blackjack

Build with a C compiler, for example:

```sh
cc -std=c99 blackjack.c -o blackjack
```

Run the executable from the directory where you want `bankroll.txt` stored. The program loads the bankroll from that file at startup, saves it after each round, and saves once more when you exit. If the file does not exist, the game starts with $100. The Blackjack game uses a fixed $10 bet per round.

The slots and roulette programs also use `bankroll.txt`, so they share the same saved bankroll when run from the same directory.
