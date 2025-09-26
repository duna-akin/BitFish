// by duna-akin on 09/26/2025
// game state header

#ifndef GAME_H
#define GAME_H

// represent the player’s state during the game.
typedef struct
{

    // which room index player is in currently, only 8 rooms so uint8
    uint8_t current_room;

    // the fish the player is carrying
    unsigned short bag_bits;
} Player;

#include <stdint.h>
#include <stdio.h>

#endif