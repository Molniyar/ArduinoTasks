/*
#include <SPI.h>
#include <Adafruit_ST7735.h>
#include <LittleFS_ImageReader.h>
 
#define PIN_CS  2
#define PIN_DC  4
#define PIN_RST 5
 
Adafruit_ST7735 tft = Adafruit_ST7735(PIN_CS,  PIN_DC, PIN_RST);
 
LittleFS_ImageReader reader; // Создаем объект считывателя
 
void setup() {
  LittleFS.begin();
  tft.initR(INITR_GREENTAB);
  tft.setRotation(2);

  //tft.fillScreen(ST77XX_BLACK);
  // Отображаем картинку с именем plane.bmp начиная с координаты 0, 0
  // Измените название файла на свое, если у вас другая картинка
  reader.drawBMP("/plane.bmp", tft, 1, -1);
  reader.drawBMP("/crystal.bmp", tft, 1, 1);

  tft.fillRect(0, 0, 16, 16, ST77XX_BLUE);
}
 
void loop() {
}//*/