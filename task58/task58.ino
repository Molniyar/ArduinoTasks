/*
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
 
#define WIFI_NAME     "Home-Yar"
#define WIFI_PASSWORD "Molniyar"
#define PIN_LED 13 
 
ESP8266WebServer server(80);
 
void showMessage() {
  server.send(200, "text/html", "Add /on to turn on");
  server.send(200, "text/html", "Add /off to turn off");

}
 
void ledOn() {
  digitalWrite(PIN_LED, HIGH);
  server.send(200, "text/html", "ON");
}
 
void ledOff() {
  digitalWrite(PIN_LED, LOW);
  server.send(200, "text/html", "OFF");
}
 
void setup() {
  Serial.begin(9600);
  Serial.println();
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);
 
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
  server.on("/on", ledOn);
  server.on("/off", ledOff);
  server.begin(); 
}
void loop() {
  server.handleClient(); 
}//*/