#include <Arduino.h>
#include <LiquidCrystal.h>
#include <Keypad.h>
#include <stdio.h>
#include <string.h>

#include "Fsm.h"
#include "Led.h"
#include "LcdDrv.h"
#include "KeypadDrv.h"
#include "map.h"

/* ---- PINS ---- */
// LCD pin definitions
static const uint8_t LCD_RS = 12;  // Register Select pin
static const uint8_t LCD_EN = 11;  // Enable pin
static const uint8_t LCD_D4 = 5;   // Data pin 4
static const uint8_t LCD_D5 = 4;   // Data pin 5
static const uint8_t LCD_D6 = 3;   // Data pin 6
static const uint8_t LCD_D7 = 2;   // Data pin 7

// Keypad row and column pins
static const uint8_t ROWS[4] = {A0, A1, A2, A3};  // Row pins
static const uint8_t COLS[4] = {6, 7, 8, 9};      // Column pins

/* ---- LCD ---- */
// Initialize LCD object with pin configuration
LiquidCrystal lcd(LCD_RS, LCD_EN, LCD_D4, LCD_D5, LCD_D6, LCD_D7);

/* ---- KEYPAD ---- */
// 4x4 keypad layout definition
const char keys[4][4] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

// Initialize Keypad object with keys and pin mappings
Keypad keypad = Keypad(makeKeymap(keys), (uint8_t*)ROWS, (uint8_t*)COLS, 4, 4);

/* ---- LED ---- */
// LED pin definitions
static const uint8_t LED_GREEN_PIN = 10;  // Green LED (unlocked state)
static const uint8_t LED_RED_PIN   = 13;  // Red LED (locked state)
Led greenLed(LED_GREEN_PIN);
Led redLed(LED_RED_PIN);

/* ---- FUNCTIONS ---- */

// Updates LED states based on current lock state
// Red LED ON when LOCKED, Green LED ON when UNLOCKED
void updateLEDs() {
    if (FSM_GetState() == LOCKED) {
        redLed.On();
        greenLed.Off();
    } else {
        redLed.Off();
        greenLed.On();
    }
}

// Displays the main menu on the LCD
// Shows available commands: Lock, Unlock, Change Password, State
void showMenu() {
  lcd.clear();
  lcd.print("0 Lock 1 Unlock");
  lcd.setCursor(0,1);
  lcd.print("2 Chg 3 State");
}


/* ---- SETUP ---- */
// Initial setup function
// Initializes all hardware components and the FSM
void setup() {
    lcd.begin(16,2);  // Initialize LCD with 16 columns and 2 rows

    // Initialize LED pins
    greenLed.Init();
    redLed.Init();

    // Initialize all system modules
    Keypad_Init(&keypad);
    LCD_Init(&lcd);
    MAP_Init();
    FSM_Init();

    printf("System ready\n");
    delay(1500);  // Display ready message for 1.5 seconds
}

/* ---- LOOP ---- */
// Main program loop
// Displays menu, reads commands, and processes user input
void loop() {
    char cmd[32];  // Buffer to store command input

    showMenu();
    MAP_Scanf(cmd, 32);   // Reads user input until '#' is pressed

    printf("CMD: %s\n", cmd);

    // Remove trailing '#' character
    cmd[strlen(cmd)-1] = '\0';

    // Skip first '*' and parse command number
    char* token = strtok(cmd + 1, "*");
    int command = atoi(token);

    // Command 0: Lock the system
    if (command == 0) {
        FSM_Lock();
        printf("LOCKED\n");
    }

    // Command 1: Unlock with password
    else if (command == 1) {
        char* pass = strtok(NULL, "*");  // Extract password from input
        if (FSM_CheckPassword(pass)) {
            FSM_Unlock();
            printf(" UNLOCKED %s\n",pass);
        } else {
            printf("WRONG PASS\n");
        }
    }

    // Command 2: Change password
    else if (command == 2) {
        char* oldp = strtok(NULL, "*");  // Extract old password
        char* newp = strtok(NULL, "*");  // Extract new password
        if (FSM_CheckPassword(oldp)) {
            FSM_ChangePassword(oldp, newp);
            printf("PASS CHANGED %s\n", newp);
        } else {
            printf("WRONG PASS\n");
        }
    }

    // Command 3: Check current state
    else if (command == 3) {
        if (FSM_GetState() == LOCKED)
            printf("STATE LOCKED\n");
        else
            printf("STATE OPEN\n");
    }

    // Invalid command
    else {
        printf("INVALID CMD\n");
    }

    updateLEDs();     // Update LED indicators based on current state
    delay(1500);      // Wait 1.5 seconds before next iteration
}