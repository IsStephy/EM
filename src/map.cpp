#include "map.h"
#include "LcdDrv.h"
#include "KeypadDrv.h"
#include <string.h>

/* ---------- PRINTF ---------- */

// Buffer to store characters for LCD display
static char line[33];

// Current index in the line buffer
static int idx = 0;

// Custom putchar function for printf redirection
// Buffers characters and prints to LCD when newline or buffer full
int map_putchar(char c, FILE* f) {
    if (c == '\n' || idx >= 31) {
        line[idx] = '\0';  // Null-terminate the string
        LCD_Print(line);   // Print buffered line to LCD
        idx = 0;           // Reset buffer index
    } else {
        line[idx++] = c;   // Add character to buffer
    }
    return 0;
}

// File stream for stdout redirection
FILE map_stdout;

/* ---------- SCANF ---------- */

// Reads input from keypad into buffer until '#' is pressed
// Returns the number of characters read
int MAP_Scanf(char* buffer, int maxLen) {
    int i = 0;
    char key;

    while (1) {
        key = Keypad_Scan();  // Scan for key press
        if (key) {
            if (key == '#') {
                buffer[i] = '\0';  // Null-terminate on '#'
                return i;           // Return number of characters read
            }
            if (i < maxLen - 1) {
                buffer[i++] = key;  // Add key to buffer
            }
        }
    }
}

/* ---------- INIT ---------- */

// Initializes the MAP module
// Redirects stdout to use LCD for printf output
void MAP_Init() {
    fdev_setup_stream(&map_stdout,
                      map_putchar,
                      NULL,
                      _FDEV_SETUP_WRITE);
    stdout = &map_stdout;  // Redirect stdout to custom stream
}