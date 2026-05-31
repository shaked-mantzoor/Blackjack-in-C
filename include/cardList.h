#ifndef CARDLIST_H
#define CARDLIST_H

#include <stdint.h>
#include <stddef.h>
#include "card.h"


//-------------- CardList Struct -----------------
typedef struct CardList{
    Card *head;
    size_t len;
} CardList;

//-------------- CardList Commands -----------------

// CardList get commands
Card *get_head(const CardList *cardlist);
size_t get_len(const CardList *cardlist);
int get_list_value(const CardList *cardlist);

// CardList set commands
void set_head(CardList *cardlist, Card *head);
void set_len(CardList *cardlist, size_t len);

// CardList commands
CardList *init_card_list();
void card_push(CardList *cardlist, Card *card);
void card_append(CardList *cardlist, Card *card);
Card *card_remove_at(CardList *cardlist, size_t index);
Card *card_draw(CardList *cardlist);
void fill_deck(CardList *cardlist);
void move_all_cards(CardList *from, CardList *to);
CardList *clear_card_list(CardList *cardlist);


#endif