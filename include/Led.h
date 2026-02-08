#ifndef LED_H
#define LED_H
#include <Arduino.h>
// Class that represents a single LED connected to a digital pin
class Led {
private:
    uint8_t pin;   // Stores the Arduino pin number where the LED is connected
public:
    // Constructor: receives the pin number and stores it
    Led(uint8_t pinNumber);
    // Initializes the LED pin as OUTPUT
    void Init();
    // Turns the LED ON (sets pin HIGH)
    void On();
    // Turns the LED OFF (sets pin LOW)
    void Off();
};
#endif
