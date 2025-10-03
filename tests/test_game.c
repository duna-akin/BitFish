// by duna-akin on 10/03/2025
// scratch file to test game state functions in game.h

#include <stdio.h>
#include <assert.h>
#include "../src/bit_manip.h"
#include "../src/game.h"

unsigned short room[8] = {0};

int main(void)
{

    Player p;
    game_init(&p);
    assert(p.current_room == 0 && p.bag_bits == 0);

    printf("All game tests passed!\n");
    return 0;
}