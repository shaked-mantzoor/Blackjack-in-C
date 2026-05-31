#ifndef CARD_H
#define CARD_H

#include <stdint.h>
#include <stddef.h>

//-------------- Rank Enum -----------------
typedef enum Rank{
    RANK_ACE = 1,
    RANK_2,
    RANK_3,
    RANK_4,
    RANK_5,
    RANK_6,
    RANK_7,
    RANK_8,
    RANK_9,
    RANK_10,
    RANK_JACK,
    RANK_QUEEN,
    RANK_KING,
} Rank;

//-------------- Suit Enum -----------------
typedef enum Suit{
    SUIT_HEARTS   = 0b0001,   // 1
    SUIT_CLUBS    = 0b0010,   // 2
    SUIT_DIAMONDS = 0b0100,   // 4
    SUIT_SPADES   = 0b1000,   // 8
} Suit;


//-------------- Card Struct -----------------
typedef struct Card{
    uint8_t data;
    struct Card *next;
} Card;


//-------------- Card Commands -----------------

// Card get commands
int get_rank(const Card *card);
int get_suit(const Card *card);
Card *get_next(const Card *card);
int get_value(const Card *card);

// Card set commands
void set_rank(Card *card, int rank);
void set_suit(Card *card, int suit);
void set_next(Card *card, Card *next);

// Card utility functions
Card *card_new(int rank, int suit);
Card *clear_card(Card *card);
#endif