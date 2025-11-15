/*#include <SPI.h>
#include <Adafruit_ST7735.h> 
 
#define PIN_CS  2
#define PIN_DC  4
#define PIN_RST 5
 
Adafruit_ST7735 tft = Adafruit_ST7735(PIN_CS,  PIN_DC, PIN_RST);
 
void setup() {
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(2); 
  tft.fillScreen(ST77XX_BLACK);
  tft.setCursor(0, 0);
  tft.setTextColor(ST77XX_WHITE);
  tft.println("/");
}
 
void loop() {
}//*/