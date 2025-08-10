// Global configuration & pin mapping
#ifndef CONFIG_H
#define CONFIG_H

// Pin mapping
#define PIN_TURBIDITY        34
#define PIN_GREEN_LED        18
#define PIN_RED_LED          19
#define PIN_RELAY_SUBMERSIBLE 25
#define PIN_RELAY_SOLENOID   27
#define PIN_BUZZER           23
#define PIN_ONE_WIRE_BUS     4
#define PIN_TRIG             17
#define PIN_ECHO             16

// Water level thresholds (cm)
#define LEVEL_MAX_FULL       7    // Kolam penuh
#define LEVEL_MIN_EMPTY      20   // Kolam kosong
#define LEVEL_NORMAL_LOW     7
#define LEVEL_NORMAL_HIGH    15

// Turbidity & temperature thresholds
#define TURBIDITY_DIRTY_THRESHOLD 48
#define TEMP_HIGH_THRESHOLD       35

// Blink / buzzer timing (ms)
#define LED_BLINK_INTERVAL   100
#define BUZZER_WARN_INTERVAL 500

// Ultrasonic sensor
#define MAX_DISTANCE_CM      100

#endif // CONFIG_H
