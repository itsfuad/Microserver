#include <Arduino.h>

// Pin definitions
#define BATTERY_ADC_PIN 34

// Constants
const float BATTERY_LOW_THRESHOLD = 3.0; // Volts
const float ADC_REF_VOLTAGE = 3.3;
const int ADC_MAX_VALUE = 4095;

// Function prototypes
float readBatteryVoltage();
void checkPowerStatus();

float readBatteryVoltage() {
  int adcValue = analogRead(BATTERY_ADC_PIN);
  float voltage = (adcValue / (float)ADC_MAX_VALUE) * ADC_REF_VOLTAGE * 2; // Assuming voltage divider
  return voltage;
}

void checkPowerStatus() {
  float batteryVoltage = readBatteryVoltage();
  if (batteryVoltage < BATTERY_LOW_THRESHOLD) {
    // Log low battery
    Serial.println("Low battery detected: " + String(batteryVoltage) + "V");
    // Optional: Send alert HTTP request
  }
}
