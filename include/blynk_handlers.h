#ifndef BLYNK_HANDLERS_H
#define BLYNK_HANDLERS_H

void blynk_init(const char* auth, const char* ssid, const char* pass);
void blynk_pushReadings();
void blynk_updateStatus();

#endif // BLYNK_HANDLERS_H
