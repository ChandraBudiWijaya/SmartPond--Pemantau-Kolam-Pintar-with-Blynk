// Main orchestrator after refactor: minimal logic here.
// NOTE: Blynk requires BLYNK_TEMPLATE_ID & BLYNK_TEMPLATE_NAME macros defined BEFORE including BlynkSimpleEsp32.h
#define BLYNK_PRINT Serial

// --- Secrets must come first for Blynk ---
#ifdef __has_include
#  if __has_include("secrets.h")
#    include "secrets.h"
#  else
#    include "secrets_example.h" // fallback dummy (will trigger warning if not replaced)
#  endif
#else
#  include "secrets_example.h"
#endif

#include <Arduino.h>
#include <Wire.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <NewPing.h>
#include <Adafruit_SSD1306.h>
#include <BlynkSimpleEsp32.h>

#include "config.h"
#include "state.h"
#include "sensors.h"
#include "display.h"
#include "control.h"
#include "blynk_handlers.h"

// Instantiate hardware objects
OneWire oneWire(PIN_ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
NewPing sonar(PIN_TRIG, PIN_ECHO, MAX_DISTANCE_CM);
Adafruit_SSD1306 display(128, 32, &Wire, -1);

// Runtime state definitions
bool manualMode = false;
bool pumpActive = false;
bool solenoidActive = false;

static BlynkTimer timer;

static void timerPushReadings() { blynk_pushReadings(); }
static void timerReadSensors() { readSensors(); }

void setup() {
  Serial.begin(115200);
  Wire.begin();

  pinMode(PIN_TURBIDITY, INPUT);
  pinMode(PIN_GREEN_LED, OUTPUT);
  pinMode(PIN_RED_LED, OUTPUT);
  pinMode(PIN_RELAY_SUBMERSIBLE, OUTPUT);
  pinMode(PIN_RELAY_SOLENOID, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  digitalWrite(PIN_RELAY_SUBMERSIBLE, HIGH);
  digitalWrite(PIN_RELAY_SOLENOID, HIGH);
  digitalWrite(PIN_GREEN_LED, LOW);
  digitalWrite(PIN_RED_LED, LOW);
  digitalWrite(PIN_BUZZER, LOW);

  display_init();
  sensors_init();
  blynk_init(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASS);

  timer.setInterval(1000L, timerPushReadings);
  timer.setInterval(2000L, timerReadSensors);

  display_bootAnimation();
  control_buzzStartup();
  readSensors();
}

void loop() {
  if (!Blynk.connected()) {
    display_noWifi();
  } else {
    display_update();
    control_updateLed();
    if (!manualMode) control_updateWaterLevel();
  }
  control_buzzWarning((turbidity > TURBIDITY_DIRTY_THRESHOLD) || (temperature > TEMP_HIGH_THRESHOLD));
  Blynk.run();
  timer.run();
}

// --- END ---