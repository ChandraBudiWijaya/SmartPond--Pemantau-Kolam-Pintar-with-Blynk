#ifndef SENSORS_H
#define SENSORS_H

#include <DallasTemperature.h>
#include <NewPing.h>

extern int turbidity;
extern float temperature;
extern int distanceCm;

void readSensors();
void sensors_init();

#endif // SENSORS_H
