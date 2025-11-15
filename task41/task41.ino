/*
#include <OneWire.h>
#include <DallasTemperature.h>
#include <LCDI2C_Multilingual.h>
 
#define ACD_PIN A0
#define BUS_PIN 12
#define DEFAULT_I2C_ADDR 0x27
 
const int Bcoef = 3950;
const int R1 = 10000;
const int Rtnom = 10000;
const float T0 = 273.15;
 
OneWire oneWire(BUS_PIN);
DallasTemperature sensors(&oneWire);
LCDI2C_Generic lcd(DEFAULT_I2C_ADDR, 16, 2);
 
void setup() {
  sensors.begin();
  lcd.init(); 
  lcd.setBacklight(0); 
}
 
void loop() {
  int value = analogRead(ACD_PIN);
  float R2 = (-R1 * value) / (value - 1023);
  float temp_outodor = 1 / (log(R2 / Rtnom) / Bcoef + 1/(25 + T0)) - T0;
 
  sensors.requestTemperatures(); 
  float temp_inroom = sensors.getTempCByIndex(0);
 
  lcd.clear();
  lcd.print("Outodor: ");
  lcd.println(temp_outodor, 1);
  lcd.print("In room: ");
  lcd.print(temp_inroom, 1);  
  delay(1000); 
}//*/