/*
#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266HTTPClient.h>
 
#define WIFI_NAME     "Home-Yar"
#define WIFI_PASSWORD "Molniyar"
 
void httpGet(String url) {
  WiFiClient client;
  HTTPClient http;
 
  if (http.begin(client, url)) {  
    Serial.print("[HTTP] GET\n");
    int httpCode = http.GET();
    if (httpCode > 0) {
      Serial.printf("[HTTP] GET code: %d\n", httpCode);
      if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();
        Serial.println(payload);
      } else {
        Serial.printf("[HTTP] GET failed, error: %s\n", http.errorToString(httpCode).c_str());
      }
      http.end();
    } else {
      Serial.println("[HTTP] Unable to connect");
    }
  }
}
 
void setup() {
  Serial.begin(9600);
  Serial.println();
 
  Serial.print("Connecting to WiFi"); 
  WiFi.mode(WIFI_STA);                                         
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println();
  Serial.println("WiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
 
  String device_name = "PinLabIoTSensor12648430";
  float temp = 22.9;
 
  httpGet("http://dweetr.io/dweet/for/" + device_name + "?temp=" + String(temp));
}
 
void loop() {
}
//*/