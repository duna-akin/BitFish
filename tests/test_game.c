// by duna-akin on 10/03/2025
// test game state functions in game.h

#include <stdio.h>
#include <assert.h>
#include "../src/bit_manip.h"
#include "../src/game.h"

unsigned short room[8] = {0};

int main(void)
{

    // clear everything first
    for (int i = 0; i < 8; i++)
        room[i] = 0;

    // IDs and self-adjacency
    for (int i = 0; i < 8; i++)
    {
        bm_set_room_id((uint8_t)i, (uint8_t)i);
        bm_set_adjacent((uint8_t)i, (uint8_t)i, true);
    }

    // simple corridor: 0 -> 1 (but not 1 -> 0)
    bm_set_adjacent(0, 1, true);

    // pond in room 1, no fish start in pond
    bm_set_pond(1, true);

    // put two fish in room 0 (12 = one, 14 = red)
    bm_set_fish(0, 12, true);
    bm_set_fish(0, 14, true);

    Player p;
    game_init(&p);
    assert(p.current_room == 0 && p.bag_bits == 0);

    bm_set_adjacent(0, 1, true);
    game_move(&p, 1);
    assert(p.current_room == 1);

    game_move(&p, 0);
    assert(p.current_room == 1);

    printf("All game tests passed!\n");
    return 0;
}