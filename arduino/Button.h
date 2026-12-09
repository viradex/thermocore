#pragma once

#include <Arduino.h>

class Button {
    private:
        int pin;

        const unsigned long debounceDelay;

        int lastReading;
        int buttonState;

        unsigned long lastChangeTime;
        unsigned long pressStartTime;

        bool pressed;
        bool longPressTriggered;

    public:
        Button(int buttonPin);

        void initialize();
        void update();
        bool wasPressed();
        bool wasLongPressed(unsigned long duration);
};
