/*
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
 
#define WIFI_NAME     "Home-Yar"
#define WIFI_PASSWORD "Molniyar"
 
ESP8266WebServer server(80);
 
void showMessage() {
  server.send(200, "text/html", "HELLO WORLD!");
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
 
  server.on("/", showMessage);
  server.begin(); 
}
void loop() {
  server.handleClient(); 
}//*/