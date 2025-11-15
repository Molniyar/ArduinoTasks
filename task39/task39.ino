/*#include <OneWire.h>
#include <DallasTemperature.h>
 
#define BUS_PIN 12 //the device is on GPIO12
 
OneWire oneWire(BUS_PIN);
DallasTemperature sensors(&oneWire);
 
void setup() {
  Serial.begin(9600);
  sensors.begin();
}
 
void loop() {
  sensors.requestTemperatures(); 
  float temperatureC = sensors.getTempCByIndex(0);
  Serial.print(temperatureC);
  Serial.println("ºC");
  delay(1000);
}//*/