/*
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
 
#define WIFI_NAME     "Home-Yar"
#define WIFI_PASSWORD "Molniyar"
 
#define PIN_LED_R 13
#define PIN_LED_G 14
#define PIN_LED_B 15
 
ESP8266WebServer server(80);
 
void indexPage() {
  String html_color = "#4AD686";
  if (server.hasArg("color")) html_color = server.arg("color"); 
 
  int duty_r = strtol(html_color.substring(1,3).c_str(), NULL, 16);
  int duty_g = strtol(html_color.substring(3,5).c_str(), NULL, 16);
  int duty_b = strtol(html_color.substring(5).c_str(), NULL, 16);
 
  analogWrite(PIN_LED_R, 255 - duty_r);
  analogWrite(PIN_LED_G, 255 - duty_g);
  analogWrite(PIN_LED_B, 255 - duty_b);
 
  String page = "<!DOCTYPE html>";
  page += "<html>";
  page += "<head>";
  page += "</head>";
  page += "<body>";
  page += "<h3>Select color:</h3>";
  page += R"(<form action="/">)";
  page += R"(<input type="color" style="height:50px;width:50%;" value="<=VALUE=>" name="color">)";
  page += R"(<input type="submit" value="Send">)";
  page += "</form>";
  page += "</body>";
  page += "</html>";
 
  page.replace("<=VALUE=>", html_color);
  server.send(200, "text/html", page); 
}
 
void setup() {
  Serial.begin(9600);
  Serial.println();
  pinMode(PIN_LED_R, OUTPUT);
  pinMode(PIN_LED_G, OUTPUT);
  pinMode(PIN_LED_B, OUTPUT);
  analogWriteRange(256);
  analogWrite(PIN_LED_R, 255);
  analogWrite(PIN_LED_G, 255);
  analogWrite(PIN_LED_B, 255);
 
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
}//*/