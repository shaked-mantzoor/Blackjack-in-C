# Blackjack

A terminal blackjack game written in C (C11).

## Build

```bash
make
```

Runs with:

```bash
./blackjack
```

Clean the binary:

```bash
make clean
```

## Project layout

| Path | Description |
|------|-------------|
| `src/main.c` | Entry point and game loop (phases: start, betting, deal, hit/stand, dealer draw, reset, end) |
| `src/game.c` | Game state and phase logic |
| `src/card.c` | Card (rank, suit) and value helpers |
| `src/cardList.c` | Deck/hand as linked list (push, draw, fill deck) |
| `src/io.c` | Console I/O (print hands, ask bet) |
| `include/*.h` | Headers for card, cardList, game, io |

## Requirements

- GCC with C11

## Author

Shaked Mantzoor

(`make about` prints the same.)

## AI Usage Disclosure

Tools used:
- ChatGPT – explanations of C concepts, Makefile guidance, debugging discussion
- Cursor – AI code completion and refactoring suggestions

AI suggestions were reviewed and adapted as needed.
All submitted code was written, tested, and understood by the author.
