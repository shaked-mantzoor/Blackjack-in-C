#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "io.h"
#include "game.h"
#include "cardList.h"
#include "card.h"


//-------------- Rank Lookup Table -----------------
static const char *rank_lookup_table[16] = {
    "Ace",
    "Two",
    "Three",
    "Four",
    "Five",
    "Six",
    "Seven",
    "Eight",
    "Nine",
    "Ten",
    "Jack",
    "Queen",
    "King"
};

//-------------- Suit Lookup Table -----------------
static const char *suit_lookup_table[16] = {
    [SUIT_HEARTS] = "Hearts",
    [SUIT_CLUBS] = "Clubs",
    [SUIT_DIAMONDS] = "Diamonds",
    [SUIT_SPADES] = "Spades"
};

//-------------- IO Commands -----------------

// Print a card list "a, b, c, d\n" format
void io_print_card_list(CardList *card_list){
    if (card_list == NULL){
        puts("Card list is NULL");
        return;
    }
    if (get_head(card_list) == NULL){
        puts("Card list is empty");
        return;
    }
    Card *card = get_head(card_list);
    while (get_next(card) != NULL){
        io_print_card(card);
        printf(", ");
        card = get_next(card);
    }
    io_print_card(card);
    printf(" (value: %d)", get_list_value(card_list));
    putchar('\n');
}

// Print a dealer hand before the first card is revealed
void io_print_dealer_hand(GameState *game_state){
    Card *card = get_head(get_dealer_hand(game_state));
    io_print_card(card);
    putchar(',');
    printf("???? of ????");
    putchar('\n');
}

void io_print_card(Card *card){
    if (card == NULL){
        puts("No card");
        return;
    }
    printf("%s of %s", rank_lookup_table[get_rank(card)-1], suit_lookup_table[get_suit(card)]);
}

int io_ask_to_bet_again(void){
    puts("Do you want to bet again? (yes/no)");
    char input[4];
    if (scanf("%3s", input) == EOF){
        puts("EOF encountered. Exiting program.");
        exit(0);
    }
    if (strcmp(input, "yes") == 0 || strcmp(input, "Yes") == 0 ){
        return 1;
    }
    if (strcmp(input, "no") == 0 || strcmp(input, "No") == 0){
        return 0;
    }
    puts("Invalid input. Please enter 'yes' or 'no'.");
    return -1;
}