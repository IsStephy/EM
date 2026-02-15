#ifndef FSM_H
#define FSM_H

// Enum representing the states of the lock system
enum LockState {
    LOCKED,      // Lock is in locked state
    UNLOCKED     // Lock is in unlocked state
};

// Initializes the Finite State Machine
// Sets up initial state and default password
void FSM_Init();

// Locks the system
// Transitions the FSM to LOCKED state
void FSM_Lock();

// Unlocks the system
// Transitions the FSM to UNLOCKED state
void FSM_Unlock();

// Returns the current state of the lock
// Returns LOCKED or UNLOCKED state
LockState FSM_GetState();

// Checks if the provided password is correct
// Returns true if password matches, false otherwise
bool FSM_CheckPassword(const char* pass);

// Changes the password from old to new
// Validates old password before updating to new password
void FSM_ChangePassword(const char* oldp, const char* newp);

#endif