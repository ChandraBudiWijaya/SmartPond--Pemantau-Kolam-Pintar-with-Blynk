#include "sensors.h"
#include "config.h"
#include <Arduino.h>

extern DallasTemperature sensors;
extern NewPing sonar;

// Global sensor reading variables (exported via sensors.h / state.h)
int turbidity = 0;
float temperature = 0;
int distanceCm = 0;

void sensors_init() {
    sensors.begin();
}

void readSensors() {
    sensors.requestTemperatures();
    float turbidityRaw = analogRead(PIN_TURBIDITY);
    turbidity = 100 - ((turbidityRaw / 4095.0f) * 100.0f);
    temperature = sensors.getTempCByIndex(0);
    distanceCm = sonar.ping_cm();
    if (distanceCm == 0) distanceCm = -1;
}
