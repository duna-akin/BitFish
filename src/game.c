// by duna-akin on 09/26/2025

#include "game.h"
#include "bit_manip.h"
#include <stdio.h>

void game_init(Player *pp)
{

    if (pp == NULL)
    {
        printf("player pointer is not initialized.");
        return;
    }

    // start from room 0 with no fish
    pp->current_room = 0;
    pp->bag_bits = 0;
}

bool game_move(Player *pp, uint8_t to_room)
{
    if (to_room < 0 || to_room > 7)
    {
        printf("Illegal room number.");
        return false;
    }

    // check adjacency
    if (bm_is_adjacent(pp->current_room, to_room))
    {
        pp->current_room = to_room;
        return true;
    }

    return false;
}