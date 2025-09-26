// by duna-akin on 9/23/2025
// scratch file to test bit manipulation functions in bit_manip.h

#include <stdio.h>
#include <assert.h>
#include "../src/bit_manip.h"

unsigned short room[8] = {0};

int main(void)
{
    // set adjacent to self
    bm_set_adjacent(0, 0, true);

    // set 0 adjacent to 1
    bm_set_adjacent(0, 1, true);

    // all work!
    printf("adj 0->0 = %d\n", bm_is_adjacent(0, 0));
    printf("adj 0->1 = %d\n", bm_is_adjacent(0, 1));
    printf("adj 0->2 = %d\n", bm_is_adjacent(0, 2));

    // test room id
    bm_set_room_id(0, 5);
    assert(bm_get_room_id(0) == 5);

    bm_set_room_id(1, 7);
    assert(bm_get_room_id(1) == 7);

    bm_set_room_id(1, 2);
    assert(bm_get_room_id(1) == 2);

    printf("All room id tests passed!\n");

    return 0;
}