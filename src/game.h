// by duna-akin on 09/26/2025
// game state header

#ifndef GAME_H
#define GAME_H

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

// represent the player’s state during the game.
typedef struct
{
    // which room index player is in currently, only 8 rooms so uint8
    uint8_t current_room;

    // the fish the player is carrying
    unsigned short bag_bits;

} Player;

// initialize a new player, player always starts in room index 0
void game_init(Player *pp);

// attempt to move a room index; true if legal move, false otherwise
bool game_move(Player *pp, uint8_t to_room);

// pick up a fish from the current room into the player's bag
bool game_pick(Player *pp, uint8_t fish_bit);

// drop fish from player bag to current room
bool game_drop(Player *pp, uint8_t fish_bit);

// check game victory condition, victory depends solely on room state: where fish are and whether they are in pond
bool game_is_victory(void);

// print game state
void game_print_menu(const Player *pp);

#endif