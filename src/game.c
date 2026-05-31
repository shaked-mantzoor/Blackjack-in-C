#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "game.h"   
#include "cardList.h"
#include "card.h"
#include "io.h"

//-------------- Game State Initialization -----------------
GameState *init_game_state(){
    GameState *game_state = (GameState *)malloc(sizeof(GameState));
    set_deck(game_state, NULL);
    set_dealer_hand(game_state, NULL);
    set_player_hand(game_state, NULL);
    set_cash(game_state, 0);
    set_pot(game_state, 0);
    set_current_phase(game_state, GAME_PHASE_START);
    return game_state;
}

//-------------- Game State Set Commands -----------------
void set_deck(GameState *game_state, CardList *deck){
    game_state->deck = deck;
}
void set_dealer_hand(GameState *game_state, CardList *dealer_hand){
    game_state->dealer_hand = dealer_hand;
}
void set_player_hand(GameState *game_state, CardList *player_hand){
    game_state->player_hand = player_hand;
}
void set_cash(GameState *game_state, int cash){
    game_state->cash = cash;
}
void set_pot(GameState *game_state, int pot){
    game_state->pot = pot;
}
void set_current_phase(GameState *game_state, GamePhase current_phase){
    game_state->current_phase = current_phase;
}
//-------------- Game State Get Commands -----------------

CardList *get_deck(GameState *game_state){
    return game_state->deck;
}
CardList *get_dealer_hand(GameState *game_state){
    return game_state->dealer_hand;
}
CardList *get_player_hand(GameState *game_state){
    return game_state->player_hand;
}
int get_cash(GameState *game_state){
    return game_state->cash;
}
int get_pot(GameState *game_state){
    return game_state->pot;
}
GamePhase get_current_phase(GameState *game_state){
    return game_state->current_phase;
}
int get_player_hand_value(GameState *game_state){
    return get_list_value(get_player_hand(game_state));
}
int get_dealer_hand_value(GameState *game_state){
    return get_list_value(get_dealer_hand(game_state));
}




//-------------- Game Commands -----------------

void game_initial_phase(GameState *game_state){
    set_deck(game_state, init_card_list());
    set_dealer_hand(game_state, init_card_list());
    set_player_hand(game_state, init_card_list());
    fill_deck(get_deck(game_state));
    set_cash(game_state, 1000);
    set_pot(game_state, 0);
    set_current_phase(game_state, GAME_PHASE_BETTING);
}

void game_betting_phase(GameState *game_state){
    printf("Cash: %d\n", get_cash(game_state));
    printf("Pot: %d\n", get_pot(game_state));
    
    if(is_game_over(game_state)){
        return;
    }
    int bet = 0;
    if (get_pot(game_state) == 0){
        puts("Minimum bet is 10.");
        puts("Enter your bet:");
        int result = scanf("%d", &bet);
        if (result == EOF){
            puts("EOF encountered. Exiting program.");
            exit(0);
        }
        if(result != 1){
            puts("Invalid input.");
            char c;
            while((c = getchar()) != '\n' && c != EOF){}
            return;
        }
        if(bet < 10){
            puts("Invalid bet: Bet is less than minimum bet.");
            return;
        }
        if(bet > get_cash(game_state)){
            puts("Invalid bet: Bet is more than player's cash.");
            return;
        }
        if(bet % 10 != 0){
            puts("Invalid bet: Bet must be a multiple of 10.");
            return;
        }
    }
    if (get_pot(game_state) != 0){
        puts("Pot is not empty. You can bet 0 to continue the game.");
        if (get_cash(game_state) == 0){
            puts("You have no cash to bet. Betting 0 and moving to game phase.");
            set_current_phase(game_state, GAME_PHASE_INITIAL_DEAL);
            return;
        }
        puts("Enter your bet:");
        int result = scanf("%d", &bet);
        if (result == EOF){
            puts("EOF encountered. Exiting program.");
            exit(0);
        }
        if(result != 1){
            puts("Invalid input.");
            char c;
            while((c = getchar()) != '\n' && c != EOF){}
            return;
        }
        if(bet < 0){
            puts("Invalid bet: Bet is less than 0.");
            return;
        }
        if(bet > get_cash(game_state)){
            puts("Invalid bet: Bet is more than player's cash.");
            return;
        }
        if(bet % 10 != 0){
            puts("Invalid bet: Bet must be a multiple of 10.");
            return;
        }
    }
    puts("Moving to game phase:");
    set_pot(game_state, get_pot(game_state) + bet);
    set_cash(game_state, get_cash(game_state) - bet);
    set_current_phase(game_state, GAME_PHASE_INITIAL_DEAL);
}

void game_initial_deal_phase(GameState *game_state){
    game_draw_card_dealer(game_state);
    game_draw_card_dealer(game_state);
    game_draw_card_player(game_state);
    game_draw_card_player(game_state);
    puts("Dealer Hand: ");
    io_print_dealer_hand(game_state);   // Prints dealer hand without the second card
    puts("Player Hand: ");
    io_print_card_list(get_player_hand(game_state));
    if (get_player_hand_value(game_state) == 21){
        puts("Black Jack!");
        int prize = get_pot(game_state) + 3 * get_pot(game_state) / 2;
        printf("You win %d cash.\n", prize);
        set_cash(game_state, get_cash(game_state) + prize);
        set_current_phase(game_state, GAME_PHASE_RESET_CARDS);
        return;
    }
    set_current_phase(game_state, GAME_PHASE_HIT_OR_STAND);
}

void game_hit_or_stand_phase(GameState *game_state){
    char input[6];
    puts("Hit or Stand?");
    if (scanf("%5s", input) == EOF){
        puts("EOF encountered. Exiting program.");
        exit(0);
    }
    if (strcmp(input, "Hit") == 0 || strcmp(input, "hit") == 0){
        game_draw_card_player(game_state);
        printf("Player Hand: ");
        io_print_card_list(get_player_hand(game_state));
        if (get_player_hand_value(game_state) > 21){
            puts("Bust!");
            set_current_phase(game_state, GAME_PHASE_RESET_CARDS);
            return;
        }
        if (get_player_hand_value(game_state) == 21){
            puts("Reached 21. Moving to dealer draw.");
            set_current_phase(game_state, GAME_PHASE_DEALER_DRAW);
            return;
        }
        return;
    }
    else if (strcmp(input, "stand") == 0 || strcmp(input, "Stand") == 0){
        puts("Moving to dealer draw.");
        set_current_phase(game_state, GAME_PHASE_DEALER_DRAW);
        return;
    }
    puts("Invalid input. Please enter 'Hit' or 'Stand'.");
    return;
}

void game_dealer_draw_phase(GameState *game_state){
    printf("Dealer Hand: ");
    io_print_card_list(get_dealer_hand(game_state));
    while(get_dealer_hand_value(game_state) < 17){
        puts("Dealer hits.");
        game_draw_card_dealer(game_state);
        printf("Dealer Hand: ");
        io_print_card_list(get_dealer_hand(game_state));
    }
    if (get_dealer_hand_value(game_state) > 21){
        puts("Dealer bust!");
        int prize = 2 * get_pot(game_state);
        printf("You win %d cash.\n", prize);
        set_cash(game_state, get_cash(game_state) + prize);
        set_current_phase(game_state, GAME_PHASE_RESET_CARDS);
        return;
    }
    if (get_player_hand_value(game_state) > get_dealer_hand_value(game_state)){
        puts("Player wins!");
        int prize = 2 * get_pot(game_state);
        printf("You win %d cash.\n", prize);
        set_cash(game_state, get_cash(game_state) + prize);
        set_current_phase(game_state, GAME_PHASE_RESET_CARDS);
        return;

    }
    if (get_player_hand_value(game_state) == get_dealer_hand_value(game_state)){
        puts("Tie!");
        puts("Bet money stays in the pot.");
        set_current_phase(game_state, GAME_PHASE_RESET_CARDS);
        return;
    }
    if (get_player_hand_value(game_state) < get_dealer_hand_value(game_state)){
        puts("Dealer wins!");
        set_current_phase(game_state, GAME_PHASE_RESET_CARDS);
        return;
    }
}
    

void game_reset_cards_phase(GameState *game_state){
    if (get_player_hand_value(game_state) != get_dealer_hand_value(game_state)){
        set_pot(game_state, 0);
    }
    move_all_cards(get_player_hand(game_state), get_deck(game_state));
    move_all_cards(get_dealer_hand(game_state), get_deck(game_state));

    printf("Cash: %d\n", get_cash(game_state));
    if (get_pot(game_state) != 0){
        printf("Pot: %d\n", get_pot(game_state));
    }
    if(is_game_over(game_state)){
        return;
    }
    while(1){
        int answer = io_ask_to_bet_again();
        if(answer == -1){
            continue;
        }
        if(answer == 1){
            set_current_phase(game_state, GAME_PHASE_BETTING);
            return;
        }
        if(answer == 0){
            set_current_phase(game_state, GAME_PHASE_END);
            return;
        }
    }
}

void game_end_phase(GameState *game_state){
    if(!is_game_over(game_state)){
        printf("You've left with %d cash.\n", get_cash(game_state));
    }
    else{
        puts("Out of cash to bet.");
    }
    puts("Game over!");
    clear_card_list(get_deck(game_state));
    clear_card_list(get_dealer_hand(game_state));
    clear_card_list(get_player_hand(game_state));
    set_current_phase(game_state, GAME_PHASE_EXIT);
    return;
}

//-------------- Game helper Commands -----------------
// Draw a card from the deck and add it to the dealer's hand
void game_draw_card_dealer(GameState *game_state){
    Card *card = card_draw(get_deck(game_state));
    if (card == NULL){
        printf("No cards left in the deck\n");
        return;
    }
    card_append(get_dealer_hand(game_state), card);
}

// Draw a card from the deck and add it to the player's hand
void game_draw_card_player(GameState *game_state){
    Card *card = card_draw(get_deck(game_state));
    if (card == NULL){
        printf("No cards left in the deck\n");
        return;
    }
    card_append(get_player_hand(game_state), card);
}

//-------------- Boolean functions -----------------

// Check if the player is lost
int is_game_over(GameState *game_state){
    if (get_pot(game_state) == 0 && get_cash(game_state) < 10){
        set_current_phase(game_state, GAME_PHASE_END);
        return 1;
    }
    return 0;
}