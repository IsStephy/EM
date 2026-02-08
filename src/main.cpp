#include <Arduino.h>
#include <stdio.h>
#include <string.h>
#include "Led.h"

// Pin where the status LED is connected
#define LED_PIN 13
// Create a Led object for the status LED
Led StatusLed(LED_PIN);
// Function used by printf to send characters to Serial
int serial_putchar(char c, FILE* f) {
    Serial.write(c);
    return 0;
}

// File stream used for stdout redirection
FILE serial_stdout;
// Buffer to store the received command
char command[32];
// Index for the command buffer
uint8_t index = 0;

void setup() {
    // Initialize serial communication
    Serial.begin(9600);
    // Initialize the LED pin
    StatusLed.Init();
    // Redirect printf output to Serial
    fdev_setup_stream(&serial_stdout, serial_putchar, NULL, _FDEV_SETUP_WRITE);
    stdout = &serial_stdout;
    // Print startup messages
    printf("System ready.\r\n");
    printf("Type: led on  or  led off\r\n");
}
void loop() {
    // Check if data is available on Serial
    while (Serial.available() > 0) {
        char c = Serial.read();
        // If Enter is pressed (end of command)
        if (c == '\n' || c == '\r') {
            // End the string
            command[index] = '\0';
            // Ignore empty commands
            if (index == 0) {
                index = 0;
                return;
            }
            // Compare received command
            if (strcmp(command, "led on") == 0) {
                StatusLed.On();
                printf("LED is ON\r\n");
            }
            else if (strcmp(command, "led off") == 0) {
                StatusLed.Off();
                printf("LED is OFF\r\n");
            }
            else {
                printf("Unknown command!\r\n");
                printf("Use: led on / led off\r\n");
            }
            // Reset buffer index for next command
            index = 0;
        }
        else {
            // Store character if buffer is not full
            if (index < sizeof(command) - 1) {
                command[index++] = c;
            }
        }
    }
}
