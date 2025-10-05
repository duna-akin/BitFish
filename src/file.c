// by duna-akin on 10/05/2025
// function to read input from text file

#include "file.h"

// the real array exists somewhere out there (extern)
extern unsigned short room[8];

bool file_load_rooms(const char *path)
{
    // open file
    FILE *file = fopen(path, "r");
    if (!file)
    {
        return false;
    }

    // loop through all 8 room entries
    for (int i = 0; i < 8; i++)
    {
        unsigned short value;

        // read hexadecimal value (0x format)
        if (fscanf(file, "0x%hx", &value) != 1)
        {
            fclose(file);
            return false;
        }

        // store the value in the room array
        room[i] = (unsigned short)value;
    }

    fclose(file);
    return true;
}