#ifndef MAP_H
#define MAP_H

#include <stdio.h>

// Initializes the MAP module
// Redirects stdout to LCD for printf functionality
void MAP_Init();

// Reads input from keypad into buffer until '#' is pressed
// Returns the number of characters read
int MAP_Scanf(char* buffer, int maxLen);

#endif