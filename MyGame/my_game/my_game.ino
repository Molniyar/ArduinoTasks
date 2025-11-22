//*
#include <ctime>
#include <iostream>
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

int shoot_time = 0;

Adafruit_ST7735 tft = Adafruit_ST7735(PIN_CS,  PIN_DC, PIN_RST);
LittleFS_ImageReader reader;

//music
class Sound {
public:
  virtual void tick(int delta_time) {}
  virtual void start() {}
  virtual bool isEnded() {return false;}
  virtual ~Sound() {}
};

int tones[8] = {262, 294, 330, 349, 392, 440, 494, 523};
enum Note {c, d, e, f, g, a, b, C};
struct NoteItem {
  int note;
  int length;
};
class Music: public Sound {
  const int tempo = 2450;
  NoteItem* list;
  int count;
public:
  Music(NoteItem* melody, int length) {
    list = melody;
    count = length;
  }
  int prev_index = count-1;
  int index = 0;
  int curr_freq = 1;
  int time, prev_time;

  void tick(int delta_time) override {
    if (isEnded()){
      analogWrite(SPEAKER_PIN, 0);
      return;
    }
    time+=delta_time;
    if( ( time - prev_time ) > (tempo / list[prev_index].length) || time < prev_time ){
      prev_time = time;
      analogWrite(SPEAKER_PIN, 512);
      curr_freq = tones[list[index].note];
      prev_index = index;
      index++;
    }
    analogWriteFreq(curr_freq);
  }
  bool isEnded() override {
    return index>=count;
  }
  void start() override {
    prev_index = count-1;
    index = 0;
  }
};

NoteItem melody[8] = {{a, 8}, {b, 2}, {c, 1}, {d, 8}, {e, 3}, {f, 4}, {g, 6}, {C, 8}};
Music music = Music(melody, 8);

class WhiteNoise: public Sound {
  int min_freq;
  int multiplier;
  int time;
public:
  WhiteNoise(int Min_freq, int Multiplier, int Time) {
    min_freq = Min_freq;
    multiplier = Multiplier;
    time = Time;
  }
  int passed_time = 0;
  void tick(int delta_time) override {
    if (isEnded()){
      analogWrite(SPEAKER_PIN, 0);
      return;
    }
    analogWriteFreq((rand()&15)*multiplier+min_freq);
    passed_time+=delta_time;
  }
  void start() override {
    passed_time = 0;
  }
  bool isEnded() override {
    return passed_time >= time;
  }
};
WhiteNoise ball = WhiteNoise(15,50,500);
WhiteNoise bomb = WhiteNoise(40,50,500);

class Shoot: public Sound {
  int min_freq;
  float multiplier;
  int max_time;
  bool invert;
public:
  Shoot(int Min_freq, float Multiplier) {
    min_freq = Min_freq;
    multiplier = Multiplier;
  }
  float freq = 0;
  void tick(int delta_time) override {
    freq+=delta_time*multiplier;
    analogWriteFreq(freq+min_freq);
  }
  void start() override {
    freq = 0;
  }
};


Shoot shoot = Shoot(1200,-0.16);

//basic_colors_array
int colors[5] = {
  0x0000,
  0xF800,
  0x07E0,
  0x001F,
  0xF81F
};
//game map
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

int current = (rand()&3);//here 0 is a bomb
int cy = 0;//always 0
int cx = 0;//player choise

void setup() {
  tft.initR(INITR_GREENTAB);
  tft.setRotation(2);

  pinMode(SPEAKER_PIN, OUTPUT); 
  analogWriteRange(1024);

  pinMode(BUTTON_ENTER, INPUT);
  pinMode(BUTTON_SELECT, INPUT);

  //map generation
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 8; j++) {
      Map[i][j] = (rand()&3);
    }
  }
}
//function that checks if the cell in goven coords is in bounds of the map
bool isInBounds(int x, int y){
  return x>=0 && x<12 && y>=0 && y<12;
}

int shooting = 0;//game sound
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
    bomb.start();
  }
  else {
    bool stay = true;//if no cell is deleted the current cell doesnt disappear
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
    } else ball.start();
  }
  current = (rand()&3);//randomising
  cy = -1;
  shoot.start();
}
void update_curr() {
  shooting = 0;
  int X = cx;
  int Y = cy;if(Y==-1)Y=9;
  if (current == 0) {//special for bomb
    tft.fillRect(X*16, Y*16, 16, 16, colors[4]);
    tft.fillRect(X*16+4, Y*16+4, 8, 8, 0xFFFF);
  }
  else tft.fillRect(X*16, Y*16, 16, 16, colors[current]);

  if (cy>=0 && cx!=-1){
    if (cy-1<0 || Map[cy-1][cx]!=0){
      use_curr();
    }
    else {cy--;shooting = 1;}
  }
}

void main_loop() {
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 8; j++) {
      tft.fillRect(j*16, i*16, 16, 16, colors[Map[i][j]]);
    }
  }

  if (select_ == HIGH && cy == -1) {// select is supposed to be pressed for some time
    cx = (cx+1)&7;
  }
  update_curr();

  select_ = LOW;
}

uint32_t loop_time_old = millis();
uint32_t ms_main, prev_ms_main = 0;
uint32_t ms_music = 0;
uint32_t ms_sound = 0, prev_ms_sound = 0;
void loop() {    
  ms_main = millis();
  ms_music = ms_main;
  ms_sound = ms_main;
  shoot_time = ms_main;

  int delta_time = ms_main - loop_time_old;
  loop_time_old = ms_main;

// Событие срабатывающее каждые 500 мс
  if( ( ms_main - prev_ms_main ) > 500 || ms_main < prev_ms_main ){
    prev_ms_main = ms_main;    
    main_loop();
  }
  enter_ = digitalRead(BUTTON_ENTER);//enter is pressed for a short time
  if (enter_ == HIGH && cy == -1) {
    cy = 9;
  }
  select_ |= digitalRead(BUTTON_SELECT);

  if(delta_time/* ( ms_sound - prev_ms_sound ) > 4 || ms_sound < prev_ms_sound*/ ){
    prev_ms_sound = ms_sound; 
    if (!ball.isEnded()){ball.tick(delta_time);}
    else if (!bomb.isEnded()){bomb.tick(delta_time);}
    else if (shooting){shoot.tick(delta_time);}
    else {
      music.tick(delta_time);
      if (music.isEnded())music.start();
    }
  }
  
}//*/