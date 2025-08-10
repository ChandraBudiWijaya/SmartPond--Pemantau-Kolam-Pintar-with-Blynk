#include <Adafruit_SSD1306.h>
#include "config.h"
#include "state.h"
#include <Arduino.h>

extern Adafruit_SSD1306 display; // Created in main

void display_init() {
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println(F("SSD1306 allocation failed"));
        while (1) {}
    }
    display.clearDisplay();
    display.display();
}

void display_bootAnimation() {
    unsigned long start = millis();
    int dots = 0;
    while (millis() - start < 3000) {
        display.clearDisplay();
        display.setTextSize(1);
        display.setTextColor(SSD1306_WHITE);
        display.setCursor(0, 0);
        display.print("Booting");
        for (int i = 0; i < dots; i++) display.print(".");
        dots = (dots + 1) % 4;
        display.display();
        delay(500);
    }
}

void display_noWifi() {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("WiFi not connected");
    display.setCursor(0, 10);
    display.println("Check AP or");
    display.setCursor(0, 20);
    display.println("Blynk config");
    display.display();
}

void display_update() {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    // Turbidity bar
    display.setCursor(0, 0);
    display.print("Turb:");
    display.print(turbidity);
    display.print("%");
    display.drawRect(60, 0, 60, 8, WHITE);
    display.fillRect(60, 0, map(turbidity, 0, 100, 0, 60), 8, WHITE);

    // Temp
    display.setCursor(0, 10);
    display.print("Temp:");
    display.print(temperature, 1);
    display.print("C");

    // Mode
    display.setCursor(80, 10);
    display.print(manualMode ? "MANUAL" : "AUTO");

    // Water level bar
    display.setCursor(0, 20);
    display.print("Lvl:");
    display.print(distanceCm);
    display.print("cm");

    display.drawRect(60, 20, 60, 8, WHITE);
    int barLength = map(distanceCm, LEVEL_MIN_EMPTY, LEVEL_MAX_FULL, 60, 0);
    barLength = constrain(barLength, 0, 60);
    display.fillRect(60, 20, barLength, 8, WHITE);

    display.display();
}
