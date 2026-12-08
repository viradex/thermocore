#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

U8G2_SH1106_128X64_NONAME_1_HW_I2C oled(
    U8G2_R0,
    U8X8_PIN_NONE
);

const unsigned long DEBOUNCE_DELAY = 30;

const int powerBtnPin = 2;
const int nextBtnPin = 3;

int lastPowerBtnReading = HIGH;
int lastNextBtnReading = HIGH;

int powerBtnState = HIGH;
int nextBtnState = HIGH;

unsigned long lastPowerBtnChange = 0;
unsigned long lastNextBtnChange = 0;

enum Screen {
    SYSTEM_SCREEN,
    POWER_CONFIRMATION_SCREEN
};

Screen currentScreen = SYSTEM_SCREEN;

bool screenNeedsUpdate = false;
bool screenSleeping = false;

float cpuLoad = 12.3;
float memUsed = 45.67;
float tempC = 68.9;
bool fanOn = false;

void setup() {
    pinMode(powerBtnPin, INPUT_PULLUP);
    pinMode(nextBtnPin, INPUT_PULLUP);

    oled.setBusClock(400000);
    oled.begin();

    Serial.begin(9600);
    renderScreen();
}

void updateButtons() {
    int powerBtnReading = digitalRead(powerBtnPin);
    int nextBtnReading = digitalRead(nextBtnPin);

    if (powerBtnReading != lastPowerBtnReading) {
        lastPowerBtnChange = millis();
        lastPowerBtnReading = powerBtnReading;
    }

    if (millis() - lastPowerBtnChange >= DEBOUNCE_DELAY) {
        if (powerBtnReading != powerBtnState) {
            powerBtnState = powerBtnReading;

            if (powerBtnState == LOW) {
                if (screenSleeping) {
                    currentScreen = SYSTEM_SCREEN;
                    screenNeedsUpdate = true;

                    oled.setPowerSave(0);
                    screenSleeping = false;
                } else if (currentScreen != POWER_CONFIRMATION_SCREEN) {
                    currentScreen = POWER_CONFIRMATION_SCREEN;
                    screenNeedsUpdate = true;
                } else {
                    oled.setPowerSave(1);
                    screenSleeping = true;
                }
            }
        }
    }

    if (nextBtnReading != lastNextBtnReading) {
        lastNextBtnChange = millis();
        lastNextBtnReading = nextBtnReading;
    }

    if (millis() - lastNextBtnChange >= DEBOUNCE_DELAY) {
        if (nextBtnReading != nextBtnState) {
            nextBtnState = nextBtnReading;

            if (nextBtnState == LOW) {
                if (currentScreen != POWER_CONFIRMATION_SCREEN) {
                    // Do something
                } else {
                    currentScreen = SYSTEM_SCREEN;
                    screenNeedsUpdate = true;
                }
            }
        }
    }
}

void drawQuadrantGrid(const char* topLeftLbl, const char* topRightLbl, const char* bottomLeftLbl, const char* bottomRightLbl) {
    const uint8_t midX = 64;
    const uint8_t midY = 32;

    oled.drawHLine(0, midY, 128);
    oled.drawVLine(midX, 0, 64);

    oled.setFont(u8g2_font_helvR08_tr);

    oled.drawStr(2, 10, topLeftLbl);
    oled.drawStr(midX + 4, 10, topRightLbl);
    oled.drawStr(2, midY + 11, bottomLeftLbl);
    oled.drawStr(midX + 4, midY + 11, bottomRightLbl);
}

void drawSystemScreen() {
    drawQuadrantGrid("CPU", "Memory", "Temperature", "Fan Status");

    oled.setFont(u8g2_font_profont15_mr);

    oled.setCursor(2, 26);
    oled.print(cpuLoad, 1);
    oled.print(F("%"));

    oled.setCursor(68, 26);
    oled.print(memUsed, 2);
    oled.print(F(" GB"));

    oled.setCursor(2, 59);
    oled.print(tempC, 1);
    oled.print(F(" C"));

    oled.drawStr(68, 59, fanOn ? "ON" : "OFF");
}

void drawPowerConfirmationScreen() {
    const char* title = "Power Off?";
    const char* subtitle = "Turn off the display?";

    oled.setFont(u8g2_font_helvB12_tr);
    uint8_t titleX = (128 - oled.getStrWidth(title)) / 2;
    oled.drawStr(titleX, 16, title);

    oled.drawHLine(0, 22, 128);

    oled.setFont(u8g2_font_helvR08_tr);
    uint8_t subX = (128 - oled.getStrWidth(subtitle)) / 2;
    oled.drawStr(subX, 38, subtitle);

    oled.setFont(u8g2_font_6x10_tr);

    oled.drawRFrame(5, 45, 55, 17, 3);
    oled.drawStr(5 + (55 - oled.getStrWidth("Confirm")) / 2, 57, "Confirm");

    oled.drawRFrame(68, 45, 55, 17, 3);
    oled.drawStr(68 + (55 - oled.getStrWidth("Cancel")) / 2, 57, "Cancel");
}


void renderScreen() {
    oled.firstPage();
    do {
        switch (currentScreen) {
            case SYSTEM_SCREEN:
                drawSystemScreen();
                break;

            case POWER_CONFIRMATION_SCREEN:
                drawPowerConfirmationScreen();
                break;
        }
    } while (oled.nextPage());
}

void loop() {
    updateButtons();

    if (screenNeedsUpdate) {
        renderScreen();
        screenNeedsUpdate = false;
    }
}
