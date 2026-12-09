#include <Arduino.h>
#include "Button.h"

// Creates a new Button instance connected to a physical pin on the Arduino.
Button::Button(int buttonPin) : pin(buttonPin), debounceDelay(30), lastReading(HIGH), buttonState(HIGH), lastChangeTime(0), pressStartTime(0), pressed(false), longPressTriggered(false) {
    pin = buttonPin;
}

// Initialize the button pin and states.
void Button::initialize() {
    pinMode(pin, INPUT_PULLUP);

    lastReading = digitalRead(pin);
    buttonState = lastReading;
}

// Gets a reading on the physical button bin, and determines whether the button has been pressed,
// accounting for switch bounce by debouncing the button.
void Button::update() {
    int reading = digitalRead(pin);

    if (reading != lastReading) {
        lastChangeTime = millis();
        lastReading = reading;
    }

    if (millis() - lastChangeTime >= debounceDelay) {
        if (reading != buttonState) {
            buttonState = reading;

            if (buttonState == LOW) {
                pressed = true;
            }
        }
    }

    if (buttonState == HIGH) {
        longPressTriggered = false;
    }
}

// Determines whether the button has been pressed, assuming update() runs regularly.
bool Button::wasPressed() {
    if (pressed) {
        pressed = false;
        return true;
    }

    return false;
}

// Determines whether the button has been held for the duration provided, in milliseconds. Assumes update() runs regularly.
bool Button::wasLongPressed(unsigned long duration) {
    if (buttonState == LOW && !longPressTriggered && millis() - pressStartTime >= duration) {
        longPressTriggered = true;
        return true;
    }

    return false;
}
