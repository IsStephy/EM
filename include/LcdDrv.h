#ifndef LCDDRV_H
#define LCDDRV_H

#include <LiquidCrystal.h>

// Initializes the LCD driver
// Sets up the LCD object for use in the system
void LCD_Init(LiquidCrystal* lcd);

// Prints a message to the LCD
// Displays the provided string on the LCD screen
void LCD_Print(const char* msg);

#endif