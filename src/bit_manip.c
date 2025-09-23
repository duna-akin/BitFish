// by duna-akin on 9/22/2025
// includes helper functions for manipulating bits

#include "bit_manip.h"

// turn on or off an adjacency bit (0-7) for a given room
void bm_set_adjacent(uint8_t from, uint8_t to, bool on)
{
    // build a "mask" with a 1 only in the position we care about.
    // Example: if to = 3, mask = 00001000 in binary.
    unsigned short mask = (unsigned short)(1u << to);

    if (on)
    {
        // turn the bit ON
        // room[from] |= mask sets that bit to 1, without touching other bits.
        room[from] = room[from] | mask;
    }
    else
    {
        // turn the bit OFF
        // ~mask flips all bits, so the target position is 0 and the rest are 1.
        // AND with that clears just that one bit.
        room[from] = room[from] & (~mask);
    }
}