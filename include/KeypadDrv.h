#ifndef KEYPADDRV_H
#define KEYPADDRV_H

#include <Keypad.h>

// Initializes the Keypad driver
// Stores the Keypad object pointer for use in the system
void Keypad_Init(Keypad* kp);

// Scans the keypad for key presses
// Returns the pressed key character, or 0 if no key is pressed
char Keypad_Scan(void);

#endif