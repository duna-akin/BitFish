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
    // show the actual room ID (not just the array index)
    printf("Room Number: %u\n\n", bm_get_room_id(pp->current_room));

    // gather adjacent rooms
    printf("Room Movement Selection:\n");
    uint8_t adj_list[8];
    size_t options = 0;

    for (uint8_t i = 0; i < 8; i++)
    {
        if (bm_is_adjacent(pp->current_room, i))
        {
            adj_list[options] = i;
            if (i == pp->current_room)
            {
                printf("%zu - stay in room %u\n", options, i);
            }
            else
            {
                printf("%zu - move to room %u\n", options, i);
            }
            options++;
        }
    }

    // print fish in bag
    printf("\nFish you have: ");
    bool has_any = false; // track if we print any fish
    for (int i = 12; i < 16; i++)
    {
        if (pp->bag_bits & (1u << i))
        {
            has_any = true;
            switch (i)
            {
            case 12:
                printf("one fish ");
                break;
            case 13:
                printf("two fish ");
                break;
            case 14:
                printf("red fish ");
                break;
            case 15:
                printf("blue fish ");
                break;
            }
        }
    }
    if (!has_any)
        printf("none"); // show "none" if bag empty
    printf("\n");

    // print available fish
    printf("Available Fish: ");
    bool found_room_fish = false; // track if any fish in room
    for (int i = 12; i < 16; i++)
    {
        if (bm_has_fish(pp->current_room, i))
        {
            found_room_fish = true;
            switch (i)
            {
            case 12:
                printf("one fish ");
                break;
            case 13:
                printf("two fish ");
                break;
            case 14:
                printf("red fish ");
                break;
            case 15:
                printf("blue fish ");
                break;
            }
        }
    }
    if (!found_room_fish)
        printf("none");
    printf("\n\n");

    // print fish options
    printf("Fish Options:\n");

    // drop options (fish in bag)
    for (int i = 12; i < 16; i++)
    {
        if (pp->bag_bits & (1u << i))
        {
            switch (i)
            {
            case 12:
                printf("%zu - put down one fish\n", options);
                break;
            case 13:
                printf("%zu - put down two fish\n", options);
                break;
            case 14:
                printf("%zu - put down red fish\n", options);
                break;
            case 15:
                printf("%zu - put down blue fish\n", options);
                break;
            }
            options++;
        }
    }

    // pick options (fish in room but not in bag)
    for (int i = 12; i < 16; i++)
    {
        if (bm_has_fish(pp->current_room, i) &&
            !(pp->bag_bits & (1u << i))) // only print if fish is in room and not already carried
        {
            switch (i)
            {
            case 12:
                printf("%zu - pick up one fish\n", options);
                break;
            case 13:
                printf("%zu - pick up two fish\n", options);
                break;
            case 14:
                printf("%zu - pick up red fish\n", options);
                break;
            case 15:
                printf("%zu - pick up blue fish\n", options);
                break;
            }
            options++;
        }
    }

    printf("------------------------------------------- \n\n");
}
