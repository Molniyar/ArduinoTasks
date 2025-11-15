/*
#include <SPI.h>
#include <Adafruit_ST7735.h>
#include "LittleFS_ImageReader.h" 
 
#define PIN_CS  2
#define PIN_DC  4
#define PIN_RST 5
 
Adafruit_ST7735 tft = Adafruit_ST7735(PIN_CS,  PIN_DC, PIN_RST);
LittleFS_ImageReader reader;
 
void setup() {
  os_update_cpu_frequency(160);
  LittleFS.begin();
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(2); 
 
  tft.fillScreen(tft.color565(255, 251, 240));
  reader.drawBMP("/time.bmp", tft, 0, 0);
 
  tft.setTextColor(tft.color565(39, 40, 51));
  tft.setTextSize(3);
  tft.setCursor(8, 125);
  tft.print("00");
  tft.setCursor(41, 125);
  tft.print(":");
  tft.setCursor(55, 125);
  tft.print("00");
  tft.setTextSize(2);
  tft.setCursor(88, 132);
  tft.print(":");
  tft.setCursor(98, 132);
  tft.print("00");
}
 
void loop() {
}//*/