/*
#include <SPI.h>
#include <Adafruit_ST7735.h>
#include "LittleFS_ImageReader.h" 
 
#define PIN_CS  2
#define PIN_DC  4
#define PIN_RST 5
 
Adafruit_ST7735 tft = Adafruit_ST7735(PIN_CS,  PIN_DC, PIN_RST);
LittleFS_ImageReader reader;
 
bool Map[10][8] = {
  {1,1,0,1,1,1,0,1},
  {0,1,1,1,1,1,1,0},
  {1,1,0,0,0,1,1,1},
  {0,1,0,1,0,1,0,1},
  {0,1,0,0,0,1,0,1},
  {1,1,1,1,0,0,0,1},
  {1,0,0,0,0,0,0,1},
  {1,0,0,0,1,0,0,1},
  {1,0,0,0,1,1,1,1},
  {1,1,1,1,1,0,0,0}
};
 
void setup() {
  os_update_cpu_frequency(160);
  LittleFS.begin();
  tft.initR(INITR_GREENTAB);// or blacktab. it depends on you prefer normal shapes or color
  tft.setRotation(2);
  tft.fillScreen(ST77XX_BLACK); 
 
  for (int y = 0; y < 10; y++) {
    for (int x = 0; x < 10; x++) {
      if (Map[y][x]) reader.drawBMP("/brick.bmp", tft, x << 4, y << 4);
    }
  }
}
 
void loop() {
}//*/