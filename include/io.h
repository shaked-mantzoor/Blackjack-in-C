#ifndef IO_H
#define IO_H

#include "game.h"
#include "cardList.h"
#include "card.h"


//-------------- IO Commands -----------------
// Print commands
void io_print_game_state(GameState *game_state);
void io_print_card_list(CardList *card_list);
void io_print_card(Card *card);
void io_print_dealer_hand(GameState *game_state);

// Input commands
int io_ask_to_bet_again(void);
#endif