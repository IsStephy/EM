#include "Led.h"
// Constructor: saves the pin number for the LED
Led::Led(uint8_t pinNumber) {
    pin = pinNumber;
}
// Initializes the LED pin
// Sets the pin as OUTPUT and turns the LED OFF by default
void Led::Init() {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
}
// Turns the LED ON
void Led::On() {
    digitalWrite(pin, HIGH);
}
// Turns the LED OFF
void Led::Off() {
    digitalWrite(pin, LOW);
}
