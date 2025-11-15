/*#include <LCDI2C_Multilingual.h>
 
#define ENC_A 13
#define ENC_B 12  
#define DEFAULT_I2C_ADDR 0x27 // Или 0x27 в зависимости от твоей платы IoT
 
LCDI2C_Generic lcd(DEFAULT_I2C_ADDR, 16, 2); 
 
bool value_a = 0;
bool value_a_old = 0;
bool value_b = 0;
int count = 0;
 
void printLcd(int number) {
  lcd.clear();
  lcd.print(number);
}
 
void setup() {
  Serial.begin(9600);
  lcd.init(); 
  lcd.setBacklight(0); 
  pinMode(ENC_A, INPUT);
  pinMode(ENC_B, INPUT);
  printLcd(count);        
}
 
void loop() {   
  value_a = digitalRead(ENC_A);
  value_b = digitalRead(ENC_B);
 
  if (value_a != value_a_old) {
    if ((value_a and value_b) or (not value_a and not value_b)) {
      count++;
      Serial.println("+");
      printLcd(count);
    } 
    else if ((not value_a and value_b) or (value_a and not value_b)) {
      count--;
      Serial.println("-");
      printLcd(count);
    }
  }
  value_a_old = value_a;
}//*/