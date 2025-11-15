/*#include <SPI.h>
#include <MFRC522.h>
 
#define PIN_SS  15
#define PIN_RST 16
 
MFRC522 rdr(PIN_SS, PIN_RST); 
 
String bytesToString(byte *bytes, byte size) {
    String str;
    for (byte i = 0; i < size; i++) {
        str += bytes[i] < 0x10 ? "0":"";
        str += String(bytes[i], HEX); 
    }
    return str;
}
 
void setup() { 
  Serial.begin(9600);
  Serial.println();
  SPI.begin();
  rdr.PCD_Init(); 
}
 
void loop() {
  if (!rdr.PICC_IsNewCardPresent()) return;
  if (!rdr.PICC_ReadCardSerial()) return;
 
  Serial.println("Card detected: " + bytesToString(rdr.uid.uidByte, 4));
  rdr.PICC_HaltA();
}*/