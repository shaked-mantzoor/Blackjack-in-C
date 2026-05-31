/*
  Course: RT_College/C2511
  Assignment: C Final Project
  Author: Shaked Mantzoor
  ID: 318774965
  Date: 21/02/2026
*/

#include <stdlib.h>
#include <stdio.h>
#include "card.h"

//-------------- Card Commands -----------------

// Card get commands
int get_rank(const Card *card){
    return (card->data >> 4) & 0x0F;
}
int get_suit(const Card *card){
    return card->data & 0x0F;
}
int get_value(const Card *card){
    int rank = get_rank(card);
    if (rank == 1) return 1;
    if (rank >= 10) return 10;
    return rank;
}
Card *get_next(const Card *card){
    return card->next;
}

// Card set commands
void set_rank(Card *card, int rank){
    card->data &= 0x0F;
    rank = (rank << 4) & 0xF0;
    card->data |= rank;
}
void set_suit(Card *card, int suit){
    card->data &= 0xF0;
    suit &= 0x0F;
    card->data |= suit;
}
void set_next(Card *card, Card *next){
    card->next = next;
}

// -------------- Card utility functions -----------------

// Allocate a new card and set the rank and suit
Card *card_new(int rank, int suit){
    Card *card = (Card *)malloc(sizeof(Card));
    set_rank(card, rank);
    set_suit(card, suit);
    set_next(card, NULL);   
    return card;
}

// Clear a card, free the card and return NULL
Card *clear_card(Card *card){
    set_next(card, NULL);
    free(card);
    return NULL;
}
