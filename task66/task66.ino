/*
#include <ESP8266WiFi.h>//shit
#include <ESP8266WebServer.h>
#include <OneWire.h>
#include <DallasTemperature.h>
 
#define AP_NAME     "WIFI_TEMP"
#define AP_PASSWORD "12345678"
#define BUS_PIN 12   //the device is on GPIO12
 
OneWire oneWire(BUS_PIN);
DallasTemperature sensors(&oneWire);
 
ESP8266WebServer server(80);
 
void showMessage() {
  sensors.requestTemperatures(); 
  float tempC = sensors.getTempCByIndex(0);
  server.send(200, "text/html", String(tempC));
}
 
void setup() {
  Serial.begin(9600);
  Serial.println();
 
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_NAME, AP_PASSWORD);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP set IP address: ");
  Serial.println(IP);
 
  server.on("/", showMessage);
  server.begin(); 
}
 
void loop() {
  server.handleClient(); 
}//*/