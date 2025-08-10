#ifndef STATE_H
#define STATE_H

#include <Arduino.h>

// Runtime state variables (extern in implementation)
extern bool manualMode;
extern bool pumpActive;
extern bool solenoidActive;

// Sensor readings (provided by sensors module)
extern int turbidity;
extern float temperature;
extern int distanceCm;

#endif // STATE_H
