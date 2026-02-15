#include "LcdDrv.h"

// Pointer to the LiquidCrystal object
static LiquidCrystal* lcd_;

// Initializes the LCD driver
// Stores the LCD object pointer and clears the display
void LCD_Init(LiquidCrystal* lcd) {
    lcd_ = lcd;
    lcd_->clear();
}

// Prints a message to the LCD
// Clears the screen, sets cursor to home position, and displays the message
void LCD_Print(const char* msg) {
    lcd_->clear();
    lcd_->setCursor(0,0);
    lcd_->print(msg);
}