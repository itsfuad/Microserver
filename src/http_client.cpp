#include <Arduino.h>
#include <HTTPClient.h>

// Function prototypes
bool performHTTPRequest(String url, String method, std::vector<String> headers, String body, int retries);

bool performHTTPRequest(String url, String method, std::vector<String> headers, String body, int retries) {
  HTTPClient http;
  http.begin(url);

  // Set headers
  for (auto& header : headers) {
    // Parse header key:value
    int colonIndex = header.indexOf(':');
    if (colonIndex > 0) {
      String key = header.substring(0, colonIndex);
      String value = header.substring(colonIndex + 1);
      http.addHeader(key, value);
    }
  }

  int httpResponseCode = -1;
  for (int i = 0; i <= retries; i++) {
    if (method == "GET") {
      httpResponseCode = http.GET();
    } else if (method == "POST") {
      httpResponseCode = http.POST(body);
    }
    // Add other methods as needed

    if (httpResponseCode > 0) {
      break;
    }
    delay(1000); // Retry delay
  }

  http.end();
  return httpResponseCode > 0;
}
