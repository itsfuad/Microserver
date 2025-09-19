#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <SD.h>
#include <SPI.h>
#include <Adafruit_BME280.h>
#include <ArduinoJson.h>

#include "scheduler.h"
#include "http_client.h"
#include "storage.h"
#include "fan_control.h"
#include "power_monitor.h"

// Pin definitions
#define SD_CS 5
#define FAN_PIN 18
#define TEMP_SENSOR_SDA 21
#define TEMP_SENSOR_SCL 22
#define BATTERY_ADC_PIN 34

// Network credentials
const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

// Global objects
AsyncWebServer server(80);
Adafruit_BME280 bme;

// Function prototypes
void setupWiFi();
void setupSD();
void setupWebServer();
void setupSensors();
void schedulerTask(void *pvParameters);
void fanControlTask(void *pvParameters);
void powerMonitorTask(void *pvParameters);

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 Cronjob Micro-Server Starting...");

  setupSD();
  setupWiFi();
  setupSensors();
  setupWebServer();

  // Create FreeRTOS tasks
  xTaskCreate(schedulerTask, "Scheduler", 4096, NULL, 1, NULL);
  xTaskCreate(fanControlTask, "FanControl", 2048, NULL, 1, NULL);
  xTaskCreate(powerMonitorTask, "PowerMonitor", 2048, NULL, 1, NULL);

  Serial.println("Setup complete.");
}

void loop() {
  // Main loop can be empty as tasks handle everything
  delay(1000);
}

void setupWiFi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
  }
  Serial.println("WiFi connected. IP: " + WiFi.localIP().toString());
}

void setupSD() {
  if (!SD.begin(SD_CS)) {
    Serial.println("SD card initialization failed!");
    return;
  }
  Serial.println("SD card initialized.");
}

void setupSensors() {
  if (!bme.begin(0x76)) {
    Serial.println("BME280 sensor not found!");
    return;
  }
  Serial.println("BME280 sensor initialized.");

  setupFanControl();
}

void setupWebServer() {
  // Serve static files from SD card
  server.serveStatic("/", SD, "/web-ui/");

  // API endpoints will be added here

  server.begin();
  Serial.println("Web server started.");
}

// Task implementations (placeholders)
void schedulerTask(void *pvParameters) {
  while (true) {
    // Scheduler logic here
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

void fanControlTask(void *pvParameters) {
  while (true) {
    // Fan control logic here
    vTaskDelay(5000 / portTICK_PERIOD_MS);
  }
}

void powerMonitorTask(void *pvParameters) {
  while (true) {
    // Power monitoring logic here
    vTaskDelay(10000 / portTICK_PERIOD_MS);
  }
}
