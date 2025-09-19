#include <Arduino.h>
#include <SD.h>
#include <SPI.h>
#include <ArduinoJson.h>

// Function prototypes
bool writeToSD(String filename, String content);
String readFromSD(String filename);
void logExecution(String jobId, String result);

bool writeToSD(String filename, String content) {
  File file = SD.open(filename, FILE_WRITE);
  if (!file) {
    return false;
  }
  file.print(content);
  file.close();
  return true;
}

String readFromSD(String filename) {
  File file = SD.open(filename);
  if (!file) {
    return "";
  }
  String content = file.readString();
  file.close();
  return content;
}

void logExecution(String jobId, String result) {
  String logEntry = String(millis()) + "," + jobId + "," + result + "\n";
  File file = SD.open("/data/runs.log", FILE_APPEND);
  if (file) {
    file.print(logEntry);
    file.close();
  }
}
