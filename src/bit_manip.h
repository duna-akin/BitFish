// by duna-akin on 9/22/2025
// includes helper functions for manipulating bits

#ifndef BIT_MANIP_H
#define BIT_MANIP_H

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

extern unsigned short room[8];

// Bit layout (16 bits total per room):
//  - bits 0-7   : adjacency list (1 means you can move to that room index)
//  - bits 8-10  : this room's id
//  - bit  11    : pond flag (1 means this room is the pond)
//  - bits 12-15 : fish bits (12=one, 13=two, 14=red, 15=blue)

enum
{
    FISH_ONE = 12,
    FISH_TWO = 13,
    FISH_RED = 14,
    FISH_BLUE = 15
};

// Getters

// Setters

#endif
