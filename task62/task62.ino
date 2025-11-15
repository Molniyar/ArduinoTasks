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
  int duty_r = 128;
  int duty_g = 128;
  int duty_b = 128;
 
  if (server.hasArg("r")) duty_r = server.arg("r").toInt(); 
  if (server.hasArg("g")) duty_g = server.arg("g").toInt();
  if (server.hasArg("b")) duty_b = server.arg("b").toInt();
 
  analogWrite(PIN_LED_R, 255 - duty_r);
  analogWrite(PIN_LED_G, 255 - duty_g);
  analogWrite(PIN_LED_B, 255 - duty_b);
 
  String page = "<!DOCTYPE html>";
  page += "<html>";
  page += "<head>";
  page += "</head>";
  page += "<body>";
  page += R"(<form action="/">)";
  page += R"(Red: <input type="number" name="r" min="0" max="255" value="<=VALUE=R=>"> <br/>)";
  page += R"(Green: <input type="number" name="g" min="0" max="255" value="<=VALUE=G=>"> <br/>)";
  page += R"(Blue: <input type="number" name="b" min="0" max="255" value="<=VALUE=B=>"> <br/>)";
  page += R"(<input type="submit" value="Send">)";
  page += "</form>";
  page += "</body>";
  page += "</html>";
 
  page.replace("<=VALUE=R=>", String(duty_r));
  page.replace("<=VALUE=G=>", String(duty_g));
  page.replace("<=VALUE=B=>", String(duty_b));
  server.send(200, "text/html", page); 
}
 
void setup() {
  Serial.begin(9600);
  Serial.println();
  pinMode(PIN_LED_R, OUTPUT);
  pinMode(PIN_LED_G, OUTPUT);
  pinMode(PIN_LED_B, OUTPUT);
  analogWriteRange(256);
  analogWrite(PIN_LED_R, 128);
  analogWrite(PIN_LED_G, 128);
  analogWrite(PIN_LED_B, 128);
 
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