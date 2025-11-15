/*
#include <ESP8266WiFi.h>
 
void setup() {
  Serial.begin(9600);
  Serial.println();
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(500);
}
 
void loop() {
  Serial.println("Scan start");
  int n = WiFi.scanNetworks();
  Serial.println("Scan done");
  if (n == 0) {
      Serial.println("no networks found");
  } else {
    Serial.print(n);
    Serial.println(" networks found");
    for (int i = 0; i < n; ++i) {
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(WiFi.SSID(i));
      Serial.print(" (");
      Serial.print(WiFi.BSSIDstr(i));
      Serial.print(", ");
      Serial.print(WiFi.channel(i));
      Serial.print(", ");
      Serial.print(WiFi.RSSI(i));
      Serial.print(", ");
 
      switch(WiFi.encryptionType(i)) {
        case AUTH_OPEN: Serial.print("OPEN, ");
        case AUTH_WEP: Serial.print("WEP, ");
        case AUTH_WPA_PSK: Serial.print("WPA-PSK, ");
        case AUTH_WPA2_PSK: Serial.print("WPA2-PSK, ");
        case AUTH_WPA_WPA2_PSK: Serial.print("WPA/WPA2-PSK, ");
        case AUTH_MAX: Serial.print("AUTH_MAX, ");
      }
 
      Serial.print(WiFi.isHidden(i));
      Serial.println(")");
    }
  }
  Serial.println();
  delay(30000);
}
//*/