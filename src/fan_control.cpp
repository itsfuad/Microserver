#include <Arduino.h>
#include <Adafruit_BME280.h>

// External declaration
extern Adafruit_BME280 bme;

// Pin definitions
#define FAN_PIN 18

// Constants
const float TEMP_THRESHOLD = 30.0; // Celsius
const int FAN_PWM_FREQ = 25000;
const int FAN_PWM_RES = 8;

// Function prototypes
void setupFanControl();
void updateFanSpeed(float temperature);

void setupFanControl() {
  ledcSetup(0, FAN_PWM_FREQ, FAN_PWM_RES);
  ledcAttachPin(FAN_PIN, 0);
}

void updateFanSpeed(float temperature) {
  int dutyCycle = 0;
  if (temperature > TEMP_THRESHOLD) {
    dutyCycle = map(temperature, TEMP_THRESHOLD, 50, 128, 255); // 50% to 100% duty
  }
  ledcWrite(0, dutyCycle);
}
