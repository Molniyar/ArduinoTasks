/*#include <SPI.h>
#include <MFRC522.h>
#include <LCDI2C_Multilingual.h>
 
#define PIN_SS  15
#define PIN_RST 16
#define BUZZER 15
#define DEFAULT_I2C_ADDR 0x27

LCDI2C_Generic lcd(DEFAULT_I2C_ADDR, 16, 2); 
 
MFRC522 rdr(PIN_SS, PIN_RST); 
 
String bytesToString(byte *bytes, byte size) {
    String str;
    for (byte i = 0; i < size; i++) {
        str += bytes[i] < 0x10 ? "0":"";
        str += String(bytes[i], HEX); 
    }
    return str;
}

void signal_ok() {
  digitalWrite(BUZZER,HIGH);
  delay(200);
  digitalWrite(BUZZER,LOW);
  delay(200);
}
 
void setup() { 
  //pinMode(BUZZER,OUTPUT);digitalWrite(BUZZER,LOW);
  Serial.begin(9600);
  Serial.println();
  SPI.begin();
  rdr.PCD_Init(); 
  
  lcd.init();
  lcd.setBacklight(0);
}
 
void loop() {
  if (!rdr.PICC_IsNewCardPresent()) return;
  if (!rdr.PICC_ReadCardSerial()) return;

  lcd.println("!");
  rdr.PICC_HaltA();
}//*/