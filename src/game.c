// by duna-akin on 10/03/2025
// functions to manipulate and change game state

#include "game.h"
#include "bit_manip.h"
#include <stdio.h>

void game_init(Player *pp)
{
    if (!pp)
    {
        return;
    }

    // start from room 0 with no fish
    pp->current_room = 0;
    pp->bag_bits = 0;
}

bool game_move(Player *pp, uint8_t to_room)
{
    // illegal move check
    if (!pp || to_room > 7 || !bm_is_adjacent(pp->current_room, to_room))
    {
        return false;
    }

    pp->current_room = to_room;
    return true;
}

bool game_pick(Player *pp, uint8_t fish_bit)
{
    // illegal fish pick-up
    if (!pp || fish_bit < 12 || fish_bit > 15 || !bm_has_fish(pp->current_room, fish_bit))
    {
        return false;
    }

    bm_set_fish(pp->current_room, fish_bit, false);
    pp->bag_bits |= (1u << fish_bit);

    return true;
}

bool game_drop(Player *pp, uint8_t fish_bit)
{
    // illegal fish drop
    if (!pp || fish_bit < 12 || fish_bit > 15 || bm_has_fish(pp->current_room, fish_bit) || (pp->bag_bits & (1u << fish_bit)) == 0)
    {
        return false;
    }

    bm_set_fish(pp->current_room, fish_bit, true);
    pp->bag_bits &= ~(1u << fish_bit);

    return true;
}

bool game_is_victory(void)
{

    int pond_index = -1;

    // loop through rooms 0 - 7
    for (uint8_t i = 0; i < 8; i++)
    {
        if (bm_is_pond(i))
        {
            // store the found index for later checks
            pond_index = (int)i;
            break;
        }
    }

    // no pond found: impossible to win
    if (pond_index == -1)
    {
        return false;
    }

    // pass the INDEX to bm_has_fish for all four fish bits (12..15)
    if (bm_has_fish((uint8_t)pond_index, 12) &&
        bm_has_fish((uint8_t)pond_index, 13) &&
        bm_has_fish((uint8_t)pond_index, 14) &&
        bm_has_fish((uint8_t)pond_index, 15))
    {
        return true;
    }

    return false;
}

void game_print_menu(const Player *pp)
{
}