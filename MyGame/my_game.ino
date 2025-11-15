//*
#include <SPI.h>
#include <Adafruit_ST7735.h>
#include "LittleFS_ImageReader.h" 
 
#define PIN_CS  2
#define PIN_DC  4
#define PIN_RST 5

#define BUTTON_ENTER 12
#define BUTTON_SELECT 16

#define SPEAKER_PIN 15

bool enter_ = LOW;
bool select_ = LOW;
 
Adafruit_ST7735 tft = Adafruit_ST7735(PIN_CS,  PIN_DC, PIN_RST);
LittleFS_ImageReader reader;

int tones[8] = {262, 294, 330, 349, 392, 440, 494, 523};
 
enum Note {c, d, e, f, g, a, b, C};
 
struct Sound {
  int note;
  int length;
}; 
 
const int tempo = 2450; 
 

Sound melody[8] = {{a, 8}, {b, 2}, {c, 1}, {d, 8}, {e, 3}, {f, 4}, 
{g, 6}, {C, 8}};

uint32_t ms_, ms1_ = 0;
int L_index = 7;
int N_index = 0;
void play_music(){
  ms_ = millis();
  if( ( ms_ - ms1_ ) > (tempo / melody[L_index].length) || ms_ < ms1_ ){
    ms1_ = ms_;
    analogWrite(SPEAKER_PIN, 512);
    analogWriteFreq(tones[melody[N_index].note]);
    L_index = (L_index+1)&7;
    N_index = (N_index+1)&7;
  }
}


int r[16] = {1,3,2,0,1,2,0,0,2,3,1,1,0,2,3,1};
int idx = 0;
int rand() {
  int result = r[idx];
  r[idx] = (r[idx]+1)&3;
  idx = (idx+3)&15;
  return result;
}

int colors[5] = {
  0x0000,
  0xF800,
  0x07E0,
  0x001F,
  0xF81F
};

int Map[10][8] = {// here 0 is void
  {1,3,2,2,1,1,2,3},
  {1,2,2,1,3,2,2,1},
  {1,2,2,1,3,2,1,3},
  {3,3,2,1,2,3,2,1},
  {3,2,1,3,1,2,1,2},
  {1,3,2,3,1,2,1,2},
  {0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0}
};

int current = rand();//here 0 is a bomb
int cy = 0;//always 0
int cx = 0;//players choise

void setup() {
  tft.initR(INITR_GREENTAB);
  tft.setRotation(2);

  pinMode(SPEAKER_PIN, OUTPUT); 
  analogWriteRange(1024);

  pinMode(BUTTON_ENTER, INPUT);
  pinMode(BUTTON_SELECT, INPUT);

  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 8; j++) {
      Map[i][j] = rand();
    }
  }
}
bool isInBounds(int x, int y){
  return x>=0 && x<12 && y>=0 && y<12;
}

int sound_effect = 0;
void use_curr() {
  if (current == 0){
    if (isInBounds(cx-1,cy-1))Map[cy-1][cx-1] = 0;
    if (isInBounds(cx  ,cy-1))Map[cy-1][cx] = 0;
    if (isInBounds(cx+1,cy-1))Map[cy-1][cx+1] = 0;

    if (isInBounds(cx-1,cy))Map[cy][cx-1] = 0;
    if (isInBounds(cx+1,cy))Map[cy][cx+1] = 0;

    if (isInBounds(cx-1,cy+1))Map[cy+1][cx-1] = 0;
    if (isInBounds(cx  ,cy+1))Map[cy+1][cx] = 0;
    if (isInBounds(cx+1,cy+1))Map[cy+1][cx+1] = 0;
    sound_effect = 2;
  }
  else {
    bool stay = true;
    if (isInBounds(cx-1,cy-1) && Map[cy-1][cx-1] == current) {Map[cy-1][cx-1] = 0; stay = false;}
    if (isInBounds(cx  ,cy-1) && Map[cy-1][cx]   == current) {Map[cy-1][cx] = 0;   stay = false;}
    if (isInBounds(cx+1,cy-1) && Map[cy-1][cx+1] == current) {Map[cy-1][cx+1] = 0; stay = false;}

    if (isInBounds(cx-1,cy) && Map[cy][cx-1] == current) {Map[cy][cx-1] = 0; stay = false;}
    if (isInBounds(cx+1,cy) && Map[cy][cx+1] == current) {Map[cy][cx+1] = 0; stay = false;}

    if (isInBounds(cx-1,cy+1) && Map[cy+1][cx-1] == current) {Map[cy+1][cx-1] = 0; stay = false;}
    if (isInBounds(cx  ,cy+1) && Map[cy+1][cx]   == current) {Map[cy+1][cx] = 0;   stay = false;}
    if (isInBounds(cx+1,cy+1) && Map[cy+1][cx+1] == current) {Map[cy+1][cx+1] = 0; stay = false;}
    if (stay){
      Map[cy][cx] = current;
    } else sound_effect = 1;
  }
  current = rand();
  cy = -1;
}
void update_curr() {
  sound_effect = 0;
  int X = cx;
  int Y = cy;if(Y==-1)Y=9;
  if (current == 0) {
    tft.fillRect(X*16, Y*16, 16, 16, colors[4]);
    tft.fillRect(X*16+4, Y*16+4, 8, 8, 0xFFFF);
  }
  else tft.fillRect(X*16, Y*16, 16, 16, colors[current]);

  if (cy>=0 && cx!=-1){
    if (cy-1<0 || Map[cy-1][cx]!=0){
      use_curr();
    }
    else {cy--;sound_effect = 3;}
  }
}
void main_loop() {
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 8; j++) {
      tft.fillRect(j*16, i*16, 16, 16, colors[Map[i][j]]);
    }
  }

  if (enter_ == HIGH) {
    cy = 9;
  }
  if (select_ == HIGH) {
    cx = (cx+1)&7;
  }
  update_curr();

  enter_ = LOW;
  select_ = LOW;
}

uint32_t ms, ms1 = 0;
void loop() {    
  ms = millis();
// Событие срабатывающее каждые 500 мс
  if( ( ms - ms1 ) > 500 || ms < ms1 ){
    ms1 = ms;    
    main_loop();
  }
  enter_ = enter_ | digitalRead(BUTTON_ENTER);
  select_ = select_ | digitalRead(BUTTON_SELECT);
  if (sound_effect == 1){analogWriteFreq(((rand()<<2)+rand())*15+50);}
  else if (sound_effect == 2){analogWriteFreq(((rand()<<2)+rand())*40+50);}
  else if (sound_effect == 3){analogWriteFreq((cy+1)*20+400);}
  else {/*analogWriteFreq(0);*/play_music();}
}//*/