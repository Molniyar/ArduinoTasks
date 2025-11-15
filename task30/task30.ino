/*#include <LCDI2C_Multilingual.h>
 
#define DEFAULT_I2C_ADDR 0x27 // Или 0x27 в зависимости от твоей платы IoT
 
LCDI2C_Generic lcd(DEFAULT_I2C_ADDR, 16, 2); 
 
byte char1[8] = {
  0b00000,
  0b01110,
  0b00011,
  0b00101,
  0b01001,
  0b10000,
  0b00000,
  0b00000
};
 
byte char2[8] = {
  0b00000,
  0b00110,
  0b01100,
  0b10010,
  0b10010,
  0b01100,
  0b00000,
  0b00000
};
 
void setup() {
  lcd.init(); 
  lcd.setBacklight(0);
  lcd.createChar(0, char1);
  lcd.createChar(1, char2);
  lcd.setCursor(0, 0); 
  lcd.write(byte(0)); 
  lcd.write(byte(1));
  lcd.print("{} @ &^%*");
}
 
void loop() {
}//*/