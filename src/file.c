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
        printf("Debug: Failed to open file\n");
        return false;
    }

    printf("Debug: File opened successfully\n");

    // loop through all 8 room entries
    for (int i = 0; i < 8; i++)
    {
        unsigned short value;

        // read hexadecimal value (0x format)
        if (fscanf(file, " 0x%hx", &value) != 1)
        {
            printf("Debug: Failed to read value at line %d\n", i + 1);
            fclose(file);
            return false;
        }

        printf("Debug: Read value %d: 0x%hx\n", i, value);

        // store the value in the room array
        room[i] = value;
    }

    fclose(file);
    printf("Debug: Successfully loaded all 8 rooms\n");
    return true;
}