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
    assert(p.current_room == 0);
    assert(p.bag_bits == 0);

    // movement: legal 0->1, illegal 1->0
    assert(game_move(&p, 1) == true);
    assert(p.current_room == 1);
    assert(game_move(&p, 0) == false);
    assert(p.current_room == 1);

    // go back to 0 by editing the map (enable 1->0), then move
    bm_set_adjacent(1, 0, true);
    assert(game_move(&p, 0) == true);
    assert(p.current_room == 0);

    // room 0 has fish 12 and 14; pick 12
    assert(bm_has_fish(0, 12) == true);
    assert(game_pick(&p, 12) == true);
    assert(bm_has_fish(0, 12) == false);    // removed from room
    assert((p.bag_bits & (1u << 12)) != 0); // added to bag

    // pick 14 as well (carry multiple fish)
    assert(game_pick(&p, 14) == true);
    assert(bm_has_fish(0, 14) == false);
    assert((p.bag_bits & (1u << 14)) != 0);

    // try picking fish not present in room
    assert(game_pick(&p, 13) == false);

    // move to pond room (1) and drop 12 there
    assert(game_move(&p, 1) == true);
    assert(game_drop(&p, 12) == true);
    assert(bm_has_fish(1, 12) == true);     // now in room
    assert((p.bag_bits & (1u << 12)) == 0); // removed from bag

    // room already has 12 -> cannot drop again
    assert(game_drop(&p, 12) == false);

    // drop 14 as well
    assert(game_drop(&p, 14) == true);
    assert(bm_has_fish(1, 14) == true);
    assert((p.bag_bits & (1u << 14)) == 0);

    // illegal drop not carrying 15
    assert(game_drop(&p, 15) == false);

    // for completeness move remaining fish (13,15) into pond:
    // pace them in room 0 first, pick and drop.
    bm_set_fish(0, 13, true);
    bm_set_fish(0, 15, true);
    assert(game_move(&p, 0) == true);
    assert(game_pick(&p, 13) == true);
    assert(game_pick(&p, 15) == true);
    assert(game_move(&p, 1) == true);
    assert(game_drop(&p, 13) == true);
    assert(game_drop(&p, 15) == true);

    // now pond (1) has 12,13,14,15
    assert(game_is_victory() == true);

    printf("All game tests passed!\n");
    return 0;
}