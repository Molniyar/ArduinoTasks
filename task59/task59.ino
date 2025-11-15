/*
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
 
#define WIFI_NAME     "Home-Yar"
#define WIFI_PASSWORD "Molniyar"
#define PIN_LED 13 
 
ESP8266WebServer server(80);
 
void indexPage() {
  if (server.hasArg("duty")) {
    analogWrite(PIN_LED, server.arg("duty").toInt());
    server.send(200, "text/html", "Duty is: " + server.arg("duty"));
  } else {
    server.send(200, "text/html", "No Duty param");
  }
}
 
void setup() {
  Serial.begin(9600);
  Serial.println();
  pinMode(PIN_LED, OUTPUT);
  analogWriteRange(1024);
  analogWrite(PIN_LED, 0);
 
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
 
  server.on("/", indexPage);
  server.begin(); 
}
void loop() {
  server.handleClient(); 
}
//*/