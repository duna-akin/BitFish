// by duna-akin on 10/05/2025

#ifndef FILE_H
#define FILE_H

#include <stdio.h>
#include <stdbool.h>

// read the 8 hex values from file, return true on success
bool file_load_rooms(const char *path);

#endif