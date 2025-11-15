/*
#include <OneWire.h>
#include <DallasTemperature.h>
#include <LCDI2C_Multilingual.h>
#include <LittleFS.h>
 
#define ACD_PIN A0
#define BUS_PIN 12
#define DEFAULT_I2C_ADDR 0x3F // Или 0x27 в зависимости от твоей платы IoT
 
const int Bcoef = 3950;
const int R1 = 10000;
const int Rtnom = 10000;
const float T0 = 273.15;
 
OneWire oneWire(BUS_PIN);
DallasTemperature sensors(&oneWire);
LCDI2C_Generic lcd(DEFAULT_I2C_ADDR, 16, 2);
 
void setup() {
  Serial.begin(9600);
  Serial.println();
  sensors.begin();
  lcd.init(); 
  lcd.setBacklight(0); 
 
  LittleFS.format();
  LittleFS.begin();
 
  Serial.print("Writing data to file");
 
  for(int i = 0; i < 30; i++) {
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
 
    String s = String(temp_outodor, 1) + ";" +  String(temp_inroom, 1) + "\n";
    s.replace('.', ',');
 
    File f = LittleFS.open("/temp_data.csv", "a");
    f.print(s);
    f.close();
 
    Serial.print(".");
    delay(2000); 
  }
 
  Serial.println();
  Serial.println("Reading data from file");
 
  File f = LittleFS.open("/temp_data.csv", "r");
  while(f.available()) Serial.write(f.read());
  f.close();
}
 
void loop() {
}//*/