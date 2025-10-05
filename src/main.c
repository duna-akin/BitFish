// by duna-akin on 10/05/2025

#include <stdio.h>
#include <string.h>

#include "bit_manip.h"
#include "game.h"
#include "file.h"

unsigned short room[8] = {0};

int main(int argc, char *argv[])
{
    // wrong number of arguments
    if (argc < 2 || argc > 3)
    {
        printf("Usage:\n  ./fish_game default\n  ./fish_game file input.txt\n");
        return 1;
    }

    // invalid args
    if ((argc == 2 && strcmp(argv[1], "default") != 0) ||
        (argc == 3 && strcmp(argv[1], "file") != 0))
    {
        printf("Invalid arguments.\nUsage:\n  ./fish_game default\n  ./fish_game file input.txt\n");
        return 1;
    }

    // default room setup call
    if (argc == 2)
    {
        // set up room IDs (each room has its index as ID)
        for (int i = 0; i < 8; i++)
        {
            bm_set_room_id(i, i);
            bm_set_adjacent(i, i, true); // self-adjacency
        }

        // set up adjacency connections (create a simple linear path)
        bm_set_adjacent(0, 1, true); // 0 -> 1
        bm_set_adjacent(1, 2, true); // 1 -> 2
        bm_set_adjacent(2, 3, true); // 2 -> 3
        bm_set_adjacent(3, 4, true); // 3 -> 4
        bm_set_adjacent(4, 5, true); // 4 -> 5
        bm_set_adjacent(5, 6, true); // 5 -> 6
        bm_set_adjacent(6, 7, true); // 6 -> 7

        // add some reverse connections for navigation
        bm_set_adjacent(1, 0, true); // 1 -> 0
        bm_set_adjacent(2, 1, true); // 2 -> 1
        bm_set_adjacent(3, 2, true); // 3 -> 2
        bm_set_adjacent(4, 3, true); // 4 -> 3
        bm_set_adjacent(5, 4, true); // 5 -> 4
        bm_set_adjacent(6, 5, true); // 6 -> 5
        bm_set_adjacent(7, 6, true); // 7 -> 6

        // set pond location (e.g., room 7)
        bm_set_pond(7, true);

        // distribute fish across different rooms
        bm_set_fish(3, FISH_ONE, true);  // one fish in room 3
        bm_set_fish(1, FISH_TWO, true);  // two fish in room 1
        bm_set_fish(4, FISH_RED, true);  // red fish in room 4
        bm_set_fish(6, FISH_BLUE, true); // blue fish in room 6
    }

    // file loaded room setup call
    if (argc == 3)
    {
        // check if we can load
        if (!file_load_rooms(argv[2]))
        {
            printf("Error: Could not load room data from file '%s'\n", argv[2]);
            return 1;
        }
    }

    // initialize and start the game
    Player player;
    game_init(&player);

    printf("Welcome to BitFish!\n");
    printf("Collect all four fish (one, two, red, blue) and bring them to the pond to win!\n\n");

    while (true)
    {
        // check for victory condition
        if (game_is_victory())
        {
            printf("\n🎉 Congratulations! You've collected all fish and brought them to the pond!\n");
            printf("You win! Thanks for playing BitFish!\n");
            break;
        }

        // display current game state and options
        game_print_menu(&player);

        // get user input
        printf("Enter your choice: ");
        int choice;
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Please enter a number.\n\n");
            // clear input buffer
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            continue;
        }

        printf("\n"); // add spacing

        // process user choice
        int option_count = 0;
        bool action_taken = false;

        // count movement options and handle movement
        for (uint8_t i = 0; i < 8; i++)
        {
            if (bm_is_adjacent(player.current_room, i))
            {
                if (choice == option_count)
                {
                    if (game_move(&player, i))
                    {
                        if (i == player.current_room)
                        {
                            printf("You stay in room %u.\n\n", bm_get_room_id(i));
                        }
                        else
                        {
                            printf("You move to room %u.\n\n", bm_get_room_id(i));
                        }
                        action_taken = true;
                        break;
                    }
                }
                option_count++;
            }
        }

        if (action_taken)
            continue;

        // handle fish drop actions (fish in bag)
        for (int fish_bit = 12; fish_bit <= 15; fish_bit++)
        {
            if (player.bag_bits & (1u << fish_bit))
            {
                if (choice == option_count)
                {
                    if (game_drop(&player, fish_bit))
                    {
                        const char *fish_names[] = {"one", "two", "red", "blue"};
                        printf("You put down the %s fish.\n\n", fish_names[fish_bit - 12]);
                        action_taken = true;
                        break;
                    }
                    else
                    {
                        printf("Cannot drop fish here.\n\n");
                        action_taken = true;
                        break;
                    }
                }
                option_count++;
            }
        }

        if (action_taken)
            continue;

        // handle fish pickup actions (fish in room but not in bag)
        for (int fish_bit = 12; fish_bit <= 15; fish_bit++)
        {
            if (bm_has_fish(player.current_room, fish_bit) &&
                !(player.bag_bits & (1u << fish_bit)))
            {
                if (choice == option_count)
                {
                    if (game_pick(&player, fish_bit))
                    {
                        const char *fish_names[] = {"one", "two", "red", "blue"};
                        printf("You pick up the %s fish.\n\n", fish_names[fish_bit - 12]);
                        action_taken = true;
                        break;
                    }
                    else
                    {
                        printf("Cannot pick up that fish.\n\n");
                        action_taken = true;
                        break;
                    }
                }
                option_count++;
            }
        }

        if (!action_taken)
        {
            printf("Invalid choice. Please try again.\n\n");
        }
    }

    return 0;
}