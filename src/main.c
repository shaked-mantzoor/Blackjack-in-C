#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "cardList.h"
#include "card.h"
#include "io.h"
#include "game.h"

int main(){

    printf("\033[2J\033[H");    // Clear screen
    srand(time(NULL));
    GameState *game_state = init_game_state();
    while(1){
        switch(get_current_phase(game_state)){
            case GAME_PHASE_START:
                game_initial_phase(game_state);
                break;
            case GAME_PHASE_BETTING:
                game_betting_phase(game_state);
                break;
            case GAME_PHASE_INITIAL_DEAL:
                game_initial_deal_phase(game_state);
                break;
            case GAME_PHASE_HIT_OR_STAND:
                game_hit_or_stand_phase(game_state);
                break;
            case GAME_PHASE_DEALER_DRAW:
                game_dealer_draw_phase(game_state);
                break;
            case GAME_PHASE_RESET_CARDS:
                game_reset_cards_phase(game_state);
                break;
            case GAME_PHASE_END:
                game_end_phase(game_state);
                break;
            case GAME_PHASE_EXIT:
                free(game_state);
                exit(0);
        }
    }
    return 0;
}