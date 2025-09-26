// by duna-akin on 9/23/2025
// scratch file to test bit manipulation functions in bit_manip.h

#include <stdio.h>
#include <assert.h>
#include "../src/bit_manip.h"

unsigned short room[8] = {0};

int main(void)
{
    // ---- adjacency ----
    bm_set_adjacent(0, 0, true); // self
    bm_set_adjacent(0, 1, true); // 0 -> 1
    assert(bm_is_adjacent(0, 0) == true);
    assert(bm_is_adjacent(0, 1) == true);
    assert(bm_is_adjacent(0, 2) == false);

    // ---- room id ----
    bm_set_room_id(0, 5);
    assert(bm_get_room_id(0) == 5);

    bm_set_room_id(1, 7);
    assert(bm_get_room_id(1) == 7);

    bm_set_room_id(1, 2); // overwrite
    assert(bm_get_room_id(1) == 2);

    // ---- pond flag (bit 11) ----
    bm_set_pond(1, true);
    assert(bm_is_pond(1) == true);
    bm_set_pond(1, false);
    assert(bm_is_pond(1) == false);

    // ---- fish bits (12..15) ----
    bm_set_fish(0, 12, true); // one
    bm_set_fish(0, 14, true); // red
    assert(bm_has_fish(0, 12) == true);
    assert(bm_has_fish(0, 14) == true);

    bm_set_fish(0, 12, false); // remove 'one'
    assert(bm_has_fish(0, 12) == false);

    printf("All bit_manip tests passed!\n");
    return 0;
}