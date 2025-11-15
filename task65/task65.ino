/*
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <OneWire.h>
#include <DallasTemperature.h>
 
#define WIFI_NAME     "Home-Yar"
#define WIFI_PASSWORD "Molniyar"
#define BUS_PIN 12    //the device is on GPIO12
 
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
 
  sensors.begin();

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
 
  server.on("/", showMessage);
  server.begin(); 
}
 
void loop() {
  server.handleClient(); 
}//*/