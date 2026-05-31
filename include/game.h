#ifndef GAME_H
#define GAME_H

#include "cardList.h"

typedef enum GamePhase{
    GAME_PHASE_EXIT,
    GAME_PHASE_START,
    GAME_PHASE_BETTING,
    GAME_PHASE_INITIAL_DEAL,
    GAME_PHASE_HIT_OR_STAND,
    GAME_PHASE_DEALER_DRAW,
    GAME_PHASE_RESET_CARDS,
    GAME_PHASE_END,
} GamePhase;


//-------------- Game State Struct -----------------
typedef struct GameState{
    CardList *deck;
    CardList *dealer_hand;
    CardList *player_hand;
    int cash;
    int pot;
    GamePhase current_phase;
} GameState;


//-------------- Game State Commands -----------------
GameState *init_game_state();

//-------------- Game State Set Commands -----------------
void set_deck(GameState *game_state, CardList *deck);
void set_dealer_hand(GameState *game_state, CardList *dealer_hand);
void set_player_hand(GameState *game_state, CardList *player_hand);
void set_cash(GameState *game_state, int cash);
void set_pot(GameState *game_state, int pot);
void set_current_phase(GameState *game_state, GamePhase current_phase);

//-------------- Game State Get Commands -----------------
CardList *get_deck(GameState *game_state);
CardList *get_dealer_hand(GameState *game_state);
CardList *get_player_hand(GameState *game_state);
int get_cash(GameState *game_state);
int get_pot(GameState *game_state);
GamePhase get_current_phase(GameState *game_state);
int get_player_hand_value(GameState *game_state);
int get_dealer_hand_value(GameState *game_state);

//-------------- Game Commands -----------------
void game_initial_phase(GameState *game_state);
void game_betting_phase(GameState *game_state);
void game_initial_deal_phase(GameState *game_state);
void game_hit_or_stand_phase(GameState *game_state);
void game_dealer_draw_phase(GameState *game_state);
void game_reset_cards_phase(GameState *game_state);
void game_end_phase(GameState *game_state);

//-------------- Game helper Commands -----------------
void game_draw_card_dealer(GameState *game_state);
void game_draw_card_player(GameState *game_state);

//-------------- Boolean functions -----------------
int is_game_over(GameState *game_state);

#endif