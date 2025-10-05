// by duna-akin on 9/23/2025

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
}