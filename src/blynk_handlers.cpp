// Urutan penting: pastikan secrets (template ID/NAME) di-include sebelum BlynkSimpleEsp32
#ifdef __has_include
#  if __has_include("secrets.h")
#    include "secrets.h"
#  else
#    include "secrets_example.h"
#  endif
#else
#  include "secrets_example.h"
#endif

// Hindari duplikasi instance global Blynk: definisikan NO_GLOBAL_BLYNK di file ini
// sehingga hanya main.cpp yang membuat objek Blynk.
#ifndef NO_GLOBAL_BLYNK
#define NO_GLOBAL_BLYNK
#endif
#include <BlynkSimpleEsp32.h>
#include "blynk_handlers.h"
#include "state.h"
#include "config.h"

extern bool manualMode;
extern bool pumpActive;
extern bool solenoidActive;

static BlynkTimer* _timerRef = nullptr;

void blynk_updateStatus() {
    Blynk.virtualWrite(V5, manualMode ? 1 : 0);
    Blynk.virtualWrite(V3, pumpActive ? 1 : 0);
    Blynk.virtualWrite(V4, solenoidActive ? 1 : 0);
}

void blynk_pushReadings() {
    Blynk.virtualWrite(V0, temperature);
    Blynk.virtualWrite(V1, turbidity);
    Blynk.virtualWrite(V2, distanceCm);
    blynk_updateStatus();
}

void blynk_init(const char* auth, const char* ssid, const char* pass) {
    Blynk.begin(auth, ssid, pass);
}

BLYNK_WRITE(V3) {
    if (manualMode) {
        int value = param.asInt();
        digitalWrite(PIN_RELAY_SUBMERSIBLE, value ? LOW : HIGH);
        pumpActive = value;
        blynk_updateStatus();
    }
}

BLYNK_WRITE(V4) {
    if (manualMode) {
        int value = param.asInt();
        digitalWrite(PIN_RELAY_SOLENOID, value ? LOW : HIGH);
        solenoidActive = value;
        blynk_updateStatus();
    }
}

BLYNK_WRITE(V5) {
    manualMode = param.asInt();
    if (!manualMode) {
        digitalWrite(PIN_RELAY_SUBMERSIBLE, HIGH);
        digitalWrite(PIN_RELAY_SOLENOID, HIGH);
        pumpActive = false;
        solenoidActive = false;
        blynk_updateStatus();
    }
}
