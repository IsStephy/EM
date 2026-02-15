#include "KeypadDrv.h"

// Pointer to the Keypad object
static Keypad* keypad_;

// Initializes the Keypad driver
// Stores the Keypad object pointer for later use
void Keypad_Init(Keypad* kp) {
    keypad_ = kp;
}

// Scans the keypad for key presses
// Returns the pressed key character, or 0 if no key is pressed
char Keypad_Scan(void) {
    return keypad_->getKey();
}