#include <stdlib.h>
#include "card.h"
#include "cardList.h"


//-------------- CardList Commands -----------------

// CardList get commands
Card *get_head(const CardList *cardlist){
    return cardlist->head;
}
size_t get_len(const CardList *cardlist){
    return cardlist->len;
}

int get_list_value(const CardList *cardlist){
    Card *head = get_head(cardlist);
    int list_value = 0;
    int ace_count = 0;
    int card_value;
    while (head != NULL){
        card_value = get_value(head);
        list_value += card_value;
        if (card_value == 1){
            ace_count++;
        }
        head = get_next(head);
    }
    while (ace_count > 0){
        if (list_value + 10 <= 21){
            list_value += 10;
            ace_count--;
            continue;
        }
        break;
    }
    return list_value;
}

// CardList set commands
void set_head(CardList *cardlist, Card *head){
    cardlist->head = head;
}
void set_len(CardList *cardlist, size_t len){
    cardlist->len = len;
}

// -------------- CardList utility functions -----------------

// Allocate a new card list and set the head and length to NULL and 0
CardList *init_card_list(){
    CardList *cardlist = (CardList *)malloc(sizeof(CardList));
    set_head(cardlist, NULL);
    set_len(cardlist, 0);
    return cardlist;
}

// Push a card to the front of the list and increment the length
void card_push(CardList *cardlist, Card *card){
    set_next(card, get_head(cardlist));
    set_head(cardlist, card);
    set_len(cardlist, get_len(cardlist) + 1);
}

// Append a card to the end of the list and increment the length
void card_append(CardList *cardlist, Card *card){
    Card *head = get_head(cardlist);
    if (head == NULL){
        set_head(cardlist, card);
        set_next(card, NULL);
        set_len(cardlist, get_len(cardlist) + 1);
        return;
    }
    while (get_next(head) != NULL){
        head = get_next(head);
    }
    set_next(head, card);
    set_next(card, NULL);
    set_len(cardlist, get_len(cardlist) + 1);
}

// Remove a card at a given index and decrement the length
Card *card_remove_at(CardList *cardlist, size_t index){
    if (get_len(cardlist) == 0){
        return NULL;
    }
    Card *removed_card = get_head(cardlist);
    if (index == 0){
        set_head(cardlist, get_next(removed_card));
        set_len(cardlist, get_len(cardlist) - 1);
        set_next(removed_card, NULL);
        return removed_card;
    }
    Card *prev = NULL;
    for (size_t i = 0; i < index; ++i){
        prev = removed_card;
        removed_card = get_next(removed_card);
    }
    set_next(prev, get_next(removed_card));
    set_next(removed_card, NULL);
    set_len(cardlist, get_len(cardlist) - 1);
    return removed_card;
}

// Draw a card from the deck and decrement the length
Card *card_draw(CardList *cardlist){
    int index = rand() % get_len(cardlist);
    return card_remove_at(cardlist, index);
}

// Fill a deck with all the possible cards and set the length to 52
void fill_deck(CardList *cardlist){
    Suit suit = SUIT_HEARTS;
    while (suit <= SUIT_SPADES){
        for (Rank rank = 1; rank <= 13; ++rank){
            Card *card = card_new(rank, suit);
            card_push(cardlist, card);
        }
        suit <<= 1;
    }
}

// Move all cards from one list to another
void move_all_cards(CardList *from, CardList *to){
    while (get_head(from) != NULL){
        card_append(to, card_remove_at(from, 0));
    }
}

// Clear a card list, free the cards and the list
CardList *clear_card_list(CardList *cardlist){
    Card *head = get_head(cardlist);
    while(head != NULL){
        Card *next = get_next(head);
        set_head(cardlist, next);
        head = clear_card(head);
        head = next;
    }
    free(cardlist);
    cardlist = NULL;
    return cardlist;
}



