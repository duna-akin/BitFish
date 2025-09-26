// by duna-akin on 9/22/2025
// includes helper functions for manipulating bits

#include "bit_manip.h"

// turn on or off an adjacency bit (0-7) for a given room
void bm_set_adjacent(uint8_t from, uint8_t to, bool on)
{
    // build a "mask" with a 1 only in the position we care about.
    // if to = 3, mask = 00001000 in binary.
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

// check whether there is a passage from one room to another
bool bm_is_adjacent(uint8_t from, uint8_t to)
{

    // build a mask that has a 1 only at position 'to'
    // initialize unsigned 1 and shift by the amount of to
    unsigned short mask = (1u << to);

    // check if mask's 1 overlaps with the room[from]'s 1
    bool condition = (room[from] & mask) != 0;
    return condition;
}

// return the 3-bit room id stored in bits 8..10
uint8_t bm_get_room_id(uint8_t idx)
{
    // move bits 8..10 down to 0..2, then keep only 3 bits (0b111 = 0x7).
    return (uint8_t)((room[idx] >> 8) & 0x7);
}

// write a 3-bit id into bits 8..10 (only the low 3 bits of id3 are used)
void bm_set_room_id(uint8_t idx, uint8_t id3)
{
    // clear bits 8..10: make a mask with 111 at 8..10, invert it, AND
    room[idx] &= ~((unsigned short)(0x7u << 8));

    // set bits 8..10: take lowest 3 bits of id3, shift into place, OR
    room[idx] |= (unsigned short)((id3 & 0x7u) << 8);
}

// true if this room is the pond (bit 11 set)
bool bm_is_pond(uint8_t idx)
{
    return (room[idx] & (unsigned short)(1u << 11)) != 0;
}

// set or clear the pond flag at bit 11
void bm_set_pond(uint8_t idx, bool on)
{
    unsigned short mask = (unsigned short)(1u << 11);

    if (on)
        room[idx] |= mask; // turn bit on
    else
        room[idx] &= ~mask; // turn bit off
}

// true if a specific fish (12=one,13=two,14=red,15=blue) is in this room
bool bm_has_fish(uint8_t idx, uint8_t fish_bit)
{
    // fish_bit is the exact bit index (12..15)
    return (room[idx] & (unsigned short)(1u << fish_bit)) != 0;
}

// place or remove a specific fish bit (12..15) in this room
void bm_set_fish(uint8_t idx, uint8_t fish_bit, bool on)
{
    unsigned short mask = (unsigned short)(1u << fish_bit);
    if (on)
        room[idx] |= mask;
    else
        room[idx] &= ~mask;
}
