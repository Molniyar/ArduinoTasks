/*#include <LCDI2C_Multilingual.h>
 
#define ACD_PIN A0   
#define DEFAULT_I2C_ADDR 0x27 // Или 0x27 в зависимости от твоей платы IoT
 
const int Bcoef = 3950;
const int R1 = 10000;
const int Rtnom = 10000;
const float T0 = 273.15;
 
int value = 0;
float R2 = 0.0;
float temp = 0.0;
 
LCDI2C_Generic lcd(DEFAULT_I2C_ADDR, 16, 2); 
 
void setup() {
  lcd.init(); 
  lcd.setBacklight(0);          
}
 
void loop() {   
  value = analogRead(ACD_PIN);
 
  R2 = (-R1 * value) / (value - 1023);
 
  temp = 1 / (log(R2 / Rtnom) / Bcoef + 1/(25 + T0)) - T0;
 
  lcd.clear();
  lcd.print("T=");
  lcd.print(temp, 1); 
  delay(1000);            
}//*/