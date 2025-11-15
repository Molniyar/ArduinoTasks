/*
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
 
#define WIFI_NAME     "Home-Yar"
#define WIFI_PASSWORD "Molniyar"
#define PIN_LED 13 
 
ESP8266WebServer server(80);
 
void indexPage() {
  int duty = 512;
  if (server.hasArg("duty")) duty = server.arg("duty").toInt(); 
  analogWrite(PIN_LED, duty);
 
  String page = "<!DOCTYPE html>";
  page += "<html>";
  page += "<head>";
  page += "</head>";
  page += "<body>";
  page += "<h2>Input led duty between 0 and 1023</h2>";
  page += R"(<form action="/">)";
  page += R"(<input type="number" name="duty" min="0" max="1023" value="<=VALUE=>">)";
  page += R"(<input type="submit" value="Send">)";
  page += "</form>";
  page += "</body>";
  page += "</html>";
 
  page.replace("<=VALUE=>", String(duty));
  server.send(200, "text/html", page); 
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
}//*/