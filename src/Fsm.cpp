#include "Fsm.h"
#include <string.h>

// Current state of the lock system
static LockState currentState;

// System password, default is "1234"
static char password[10] = "1234";

// Initializes the Finite State Machine
// Sets the initial state to LOCKED
void FSM_Init() {
    currentState = LOCKED;
}

// Locks the system
// Transitions the FSM to LOCKED state
void FSM_Lock() {
    currentState = LOCKED;
}

// Unlocks the system
// Transitions the FSM to UNLOCKED state
void FSM_Unlock() {
    currentState = UNLOCKED;
}

// Returns the current state of the lock
// Returns either LOCKED or UNLOCKED
LockState FSM_GetState() {
    return currentState;
}

// Checks if the provided password matches the stored password
// Returns true if passwords match, false otherwise
bool FSM_CheckPassword(const char* pass) {
    return strcmp(pass, password) == 0;
}

// Changes the password from old to new
// Updates password only if old password is correct
void FSM_ChangePassword(const char* oldp, const char* newp) {
    if (strcmp(oldp, password) == 0) {
        strcpy(password, newp);
    }
}