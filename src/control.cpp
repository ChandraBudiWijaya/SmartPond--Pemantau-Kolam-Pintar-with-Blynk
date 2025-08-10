#include <Arduino.h>
#include "config.h"
#include "state.h"
#include "control.h"
#include "display.h"

void control_updateLed() {
    bool bahaya = turbidity > TURBIDITY_DIRTY_THRESHOLD || temperature > TEMP_HIGH_THRESHOLD;
    static unsigned long lastBlink = 0;
    static bool ledState = false;

    if (bahaya) {
        if (millis() - lastBlink >= LED_BLINK_INTERVAL) {
            ledState = !ledState;
            digitalWrite(PIN_RED_LED, ledState);
            lastBlink = millis();
        }
        digitalWrite(PIN_GREEN_LED, LOW);
    } else {
        digitalWrite(PIN_RED_LED, LOW);
        digitalWrite(PIN_GREEN_LED, HIGH);
    }
}

void control_buzzStartup() {
    for (int i = 0; i < 2; i++) {
        digitalWrite(PIN_BUZZER, HIGH);
        delay(200);
        digitalWrite(PIN_BUZZER, LOW);
        delay(200);
    }
}

void control_buzzWarning(bool on) {
    static unsigned long lastBuzz = 0;
    static bool buzzState = false;

    if (on && millis() - lastBuzz >= BUZZER_WARN_INTERVAL) {
        buzzState = !buzzState;
        digitalWrite(PIN_BUZZER, buzzState);
        lastBuzz = millis();
    } else if (!on) {
        digitalWrite(PIN_BUZZER, LOW);
    }
}

void control_updateWaterLevel() {
    bool pumpWasActive = pumpActive;
    bool solenoidWasActive = solenoidActive;

    if (turbidity > TURBIDITY_DIRTY_THRESHOLD) {
        if (distanceCm <= LEVEL_MIN_EMPTY) {
            digitalWrite(PIN_RELAY_SUBMERSIBLE, LOW);
            digitalWrite(PIN_RELAY_SOLENOID, HIGH);
            pumpActive = true;
            solenoidActive = false;
        } else {
            digitalWrite(PIN_RELAY_SUBMERSIBLE, HIGH);
            digitalWrite(PIN_RELAY_SOLENOID, LOW);
            pumpActive = false;
            solenoidActive = true;
            if (distanceCm <= LEVEL_NORMAL_HIGH) {
                digitalWrite(PIN_RELAY_SOLENOID, HIGH);
                solenoidActive = false;
            }
        }
    } else {
        if (distanceCm >= LEVEL_MIN_EMPTY) {
            digitalWrite(PIN_RELAY_SOLENOID, LOW);
            digitalWrite(PIN_RELAY_SUBMERSIBLE, HIGH);
            solenoidActive = true;
            pumpActive = false;
        } else if (distanceCm <= LEVEL_MAX_FULL) {
            digitalWrite(PIN_RELAY_SUBMERSIBLE, LOW);
            digitalWrite(PIN_RELAY_SOLENOID, HIGH);
            pumpActive = true;
            solenoidActive = false;
            if (distanceCm >= LEVEL_NORMAL_LOW) {
                digitalWrite(PIN_RELAY_SUBMERSIBLE, HIGH);
                pumpActive = false;
            }
        } else {
            digitalWrite(PIN_RELAY_SOLENOID, HIGH);
            digitalWrite(PIN_RELAY_SUBMERSIBLE, HIGH);
            solenoidActive = false;
            pumpActive = false;
        }
    }

    if (pumpWasActive != pumpActive || solenoidWasActive != solenoidActive) {
        // Blynk status update akan dipicu dari loop melalui handler timer
    }
}
