//*
#include <ctime>
#include <iostream>
#include <SPI.h>
#include <Adafruit_ST7735.h>
#include "LittleFS_ImageReader.h" 
#include <stack>
#include <string>
 
#define PIN_CS  2
#define PIN_DC  4
#define PIN_RST 5

#define BUTTON_ENTER 12
#define BUTTON_SELECT 16

#define SPEAKER_PIN 15

int gamemode = 0;

bool enter_ = LOW;
bool select_ = LOW;

int shoot_time = 0;

int updated_coords[] = {-1,-1};

Adafruit_ST7735 tft = Adafruit_ST7735(PIN_CS,  PIN_DC, PIN_RST);
LittleFS_ImageReader reader;

int shooting = 0;//game sound

//music
class Sound {
public:
  virtual void tick(int delta_time) {}
  virtual void start() {}
  virtual bool isEnded() {return false;}
  virtual ~Sound() {}
};

int tones[14] = {262, 294, 330, 349, 392, 440, 494, 523, 587, 659, 698, 784, 880, 987};
enum Note {c, d, e, f, g, a, b, C, D, E, F, G, A, B};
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

NoteItem melody[36] = {{E, 4}, {b, 8}, {C, 8}, {D, 4}, {C, 8}, {b, 8}, {a, 4}, {a, 8}, {C, 8}, {E, 4}, {D, 8}, {C, 8}, {b, 2}, {C, 4}, {D, 4}, {E, 4}, {C, 4}, {a, 4}, {a, 2}, {D, 2}, {F, 8}, {A, 4}, {G, 8}, {F, 8}, {E, 2}, {C, 8}, {E, 4}, {D, 8}, {C, 8}, {b, 4}, {C, 8}, {D, 4}, {E, 8}, {C, 4}, {a, 8}, {a, 4}};
Music music = Music(melody, 36);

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
class Map {
  int** array;
  int xSize;
  int ySize;
public:
  Map() {
    xSize = 0;
    ySize = 0;
  }
  Map(int** map, int x_size, int y_size) {
    array = map;
    xSize = x_size;
    ySize = y_size;
  }
  int get(int x, int y){
    return array[y][x];
  }
  void set(int x, int y, int value){
    array[y][x] = value;
  }
  int getRows() {
    return ySize;
  }
  int getCols() {
    return xSize;
  }
};

void draw_map(Map map) {
  int scale = 16;
  int rows = map.getRows();
  int cols = map.getCols();
  for (int y = 0; y < rows; y++) {
    for (int x = 0; x < cols; x++) {
      tft.fillRect(x*scale, y*scale, scale, scale, colors[map.get(x,y)]);//WTF is going on here 
    }
  }
}

Map MAP;

//setup
int current = (rand()&3);//here 0 is a bomb
int cy = 0;//always 0
int cx = 0;//player choise

//function that checks if the cell in given coords is in bounds of the map
bool isInBounds(int x, int y){
  return x>=0 && x<8 && y>=0 && y<10;
}
//class
class Screen {
public:
  virtual void draw() {}
  virtual void tick(int delta_time) {}
  //virtual ~Screen {}
};

class Blocks: public Screen {
  Map map;

  //int to_draw_index = -1;
  //int to_draw[16][2] = {{-1,-1},{-1,-1},{-1,-1},{-1,-1},{-1,-1},{-1,-1},{-1,-1},{-1,-1},{-1,-1},{-1,-1},{-1,-1},{-1,-1},{-1,-1},{-1,-1},{-1,-1},{-1,-1}};
public:
  Blocks() {
    int rows = 10;
    int cols = 8;
    int** matrix = new int*[rows];

    for (int i = 0; i < rows; i++) {
      matrix[i] = new int[cols];
      for (int j = 0; j < cols; j++) {
        matrix[i][j] = 0;
      }
    }
    
    map = Map(matrix,rows,cols);
    //*
    for (int i = 0; i < 6; i++) {
      for (int j = 0; j < cols; j++) {
        map.set(j,i,rand()&3);
      }
    }
    //*/
  }
  void redraw() {
    draw_map(map);
  }
  void draw(int X, int Y, bool draw_curr) {
    if(Y==-1)Y=9;

    int i = Y-1; if (i==-1) i=0;
    int I = Y+1; if (I>=10) I=9;
    int j = X-1; if (j==-1) j=0;
    int J = X+1; if (J>=8)  J=7;
    for (; i <= I; i++) {
      for (int j_ = j; j_ <= J; j_++) {tft.fillRect(j_*16, i*16, 16, 16, colors[map.get(j_,i)]);}
    }
    if (draw_curr){
      tft.fillRect(7*16, 9*16, 16, 16, colors[map.get(7,9)]);

      if (current == 0) {//special for bomb
        tft.fillRect(X*16, Y*16, 16, 16, colors[4]);
        tft.fillRect(X*16+4, Y*16+4, 8, 8, 0xFFFF);
      }
      else tft.fillRect(X*16, Y*16, 16, 16, colors[current]);
    }
  }
  void use_c() {
    if (current == 0){
      if (isInBounds(cx-1,cy-1))map.set(cx-1,cy-1,0);
      if (isInBounds(cx  ,cy-1))map.set(cx,cy-1,0);
      if (isInBounds(cx+1,cy-1))map.set(cx+1,cy-1,0);
      if (isInBounds(cx-1,cy))map.set(cx-1,cy,0);
      if (isInBounds(cx+1,cy))map.set(cx+1,cy,0);
      if (isInBounds(cx-1,cy+1))map.set(cx-1,cy+1,0);
      if (isInBounds(cx  ,cy+1))map.set(cx,cy+1,0);
      if (isInBounds(cx+1,cy+1))map.set(cx+1,cy+1,0);
      bomb.start();
    }
    else {
      bool stay = true;//if no cell is deleted the current cell doesnt disappear
      if (isInBounds(cx-1,cy-1) && map.get(cx-1,cy-1) == current) {map.set(cx-1,cy-1,0); stay = false;}
      if (isInBounds(cx  ,cy-1) && map.get(cx,cy-1)   == current) {map.set(cx,cy-1,0);   stay = false;}
      if (isInBounds(cx+1,cy-1) && map.get(cx+1,cy-1) == current) {map.set(cx+1,cy-1,0); stay = false;}
      if (isInBounds(cx-1,cy)   && map.get(cx-1,cy) == current)   {map.set(cx-1,cy,0); stay = false;}
      if (isInBounds(cx+1,cy)   && map.get(cx+1,cy) == current)   {map.set(cx+1,cy,0); stay = false;}
      if (isInBounds(cx-1,cy+1) && map.get(cx-1,cy+1) == current) {map.set(cx-1,cy+1,0); stay = false;}
      if (isInBounds(cx  ,cy+1) && map.get(cx,cy+1)   == current) {map.set(cx,cy+1,0);   stay = false;}
      if (isInBounds(cx+1,cy+1) && map.get(cx+1,cy+1) == current) {map.set(cx+1,cy+1,0); stay = false;}
      if (stay){
        map.set(cx,cy,current);
      } else ball.start();
    }
    shoot.start();
    draw(cx,cy,false);
    current = (rand()&3);//randomising
    cy = -1;
  }
  void update_c() {
    shooting = 0;

    if (cy>=0 && cx!=-1){
      if (cy-1<0 || map.get(cx,cy-1)!=0){
        use_c();
      }
      else {cy--;shooting = 1;}
    }
    draw(cx,cy,true);
  }
  void update() {
    if (select_ == HIGH && cy == -1) {cx = (cx+1)&7;}
    if (enter_ == HIGH && cy == -1) {
      cy = 9;
    }
    update_c();
    select_ = LOW;
    enter_ = LOW;
  }
  int time_ = 0;
  void tick(int delta_time) override {
    time_+=delta_time;
    if (time_ >= 500){
      update();
      time_ = 0;
    }
  }
};

struct Coord {
  int x;
  int y;
};

class Chain: public Screen {
  bool deleted = false;
  Map map;
  std::stack<Coord> draw_stack;
public:
  Chain() {
    int rows = 10;
    int cols = 8;
    int** matrix = new int*[rows];
    for (int i = 0; i < rows; i++) {
      matrix[i] = new int[cols];
      for (int j = 0; j < cols; j++) {
        matrix[i][j] = 0;
      }
    }
    map = Map(matrix,cols,rows);
    for (int i = 0; i < 6; i++) {
      for (int j = 0; j < cols; j++) {
        //map.set(j,i,rand()&3);
        map.set(j,i,rand()&3);
      }
    }
  }
  void delete_(int x, int y, int type, int to_type) {
    std::stack<Coord> fill_stack;
    for (;;) {
      draw_stack.push({x,y});
      if (map.get(x,y)==type)map.set(x,y,to_type);
      if      (isInBounds(x+1,y) && map.get(x+1,y)==type) {fill_stack.push({x,y}); x++; deleted = true;}
      else if (isInBounds(x-1,y) && map.get(x-1,y)==type) {fill_stack.push({x,y}); x--; deleted = true;}
      else if (isInBounds(x,y+1) && map.get(x,y+1)==type) {fill_stack.push({x,y}); y++; deleted = true;}
      else if (isInBounds(x,y-1) && map.get(x,y-1)==type) {fill_stack.push({x,y}); y--; deleted = true;}
      else if (fill_stack.size() == 0) {break;}
      else {
        x = fill_stack.top().x;
        y = fill_stack.top().y;
        fill_stack.pop();
      }
    }
  }
  void redraw() {
    draw_map(map);
  }
  void draw(bool draw_curr) {
    //redraw();
    int X = cx;
    int Y = cy;
    if(Y==-1)Y=9;
    while (!draw_stack.empty()) {
      int x = draw_stack.top().x;
      int y = draw_stack.top().y;
      tft.fillRect(x*16, y*16, 16, 16, colors[map.get(x,y)]);
      draw_stack.pop();
    }
    if (draw_curr){
      tft.fillRect(7*16, 9*16, 16, 16, colors[map.get(7,9)]);

      if (current == 0) {//special for bomb
        tft.fillRect(X*16, Y*16, 16, 16, colors[4]);
        tft.fillRect(X*16+4, Y*16+4, 8, 8, 0xFFFF);
      }
      else tft.fillRect(X*16, Y*16, 16, 16, colors[current]);
      if (Y<9){
        tft.fillRect(X*16, (Y+1)*16, 16, 16, colors[map.get(X,Y+1)]);
      }
      if (X>0){
        tft.fillRect((X-1)*16, Y*16, 16, 16, colors[map.get(X-1,Y)]);
      }
      if (X<7){
        tft.fillRect((X+1)*16, Y*16, 16, 16, colors[map.get(X+1,Y)]);
      }
    }
  }
  void use() {
    if (current == 0){
      delete_(cx,cy,1,0);
      delete_(cx,cy,2,0);
      delete_(cx,cy,3,0);
      bomb.start();
    }
    else {
      deleted = false;
      delete_(cx,cy,current,0);
      if (!deleted){
        map.set(cx,cy,current);
      } else ball.start();
    }
    shoot.start();
    draw(false);
    current = (rand()&3);//randomising
    cy = -1;
  }
  void update_c() {
    shooting = 0;

    if (cy>=0 && cx!=-1){
      if (cy-1<0 || map.get(cx,cy-1)!=0){
        use();
      }
      else {cy--;shooting = 1;}
    }
    draw(true);
  }
  void update() {
    if (select_ == HIGH && cy == -1) {cx = (cx+1)&7;}
    if (enter_ == HIGH && cy == -1) {
      cy = 9;
    }
    update_c();
    select_ = LOW;
    enter_ = LOW;
  }

  int time_ = 0;
  void tick(int delta_time) override {
    time_+=delta_time;
    if (time_ >= 500){
      update();
      time_ = 0;
    }
  }
};

Blocks gamemode1;
Chain gamemode2;

class Choose: public Screen {
  int chosen = 1;
public:
  Choose() {}
  void draw() {
    String game_names[4] = {"Game 1", "Game 2", "<no_game>", "<no_game>"};
    tft.setTextSize(2);
    for (int i = 0; i < 4; i++){
      if (i == chosen-1) {tft.setTextColor(0xFC3F);}
      else tft.setTextColor(0x003F);
      tft.setCursor(8, (i+1)*32+8);
      tft.print(game_names[i]);
    }
  }
  void redraw() {
    tft.fillScreen(ST77XX_BLACK);
    draw();
  }
  void update() {
    draw();
    if (select_ == HIGH) {
      chosen++;
      if (chosen > 4) chosen = 1;
    }
    if (enter_ == HIGH) {
      if (chosen == 1){gamemode = 1;gamemode1.redraw();}
      else if (chosen == 2){gamemode = 2;gamemode2.redraw();}
    }
    select_ = LOW;
    enter_ = LOW;
  }
  int time_ = 0;
  void tick(int delta_time) override {
    time_+=delta_time;
    if (time_ >= 500){
      update();
      time_ = 0;
    }
  }
};
Choose gamemode0;


void setup() {
  tft.initR(INITR_GREENTAB);
  tft.setRotation(2);

  pinMode(SPEAKER_PIN, OUTPUT); 
  analogWriteRange(1024);

  pinMode(BUTTON_ENTER, INPUT);
  pinMode(BUTTON_SELECT, INPUT);

  int rows = 10;
  int cols = 8;
  int** matrix = new int*[rows];
  for (int i = 0; i < rows; i++) {matrix[i] = new int[cols];}
  MAP = Map(matrix,rows,cols);

  //map generation
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 8; j++) {
      MAP.set(j,i,rand()&3);
      //MAP_[i][j] = (rand()&3);
    }
  }
  gamemode0.redraw();
  //gamemode2.redraw();
}
void draw(int X, int Y, bool draw_curr, Map map) {
  if(Y==-1)Y=9;

  int i = Y-1; if (i==-1) i=0;
  int I = Y+1; if (I>=10) I=9;
  int j = X-1; if (j==-1) j=0;
  int J = X+1; if (J>=8)  J=7;
  for (; i <= I; i++) {
    for (int j_ = j; j_ <= J; j_++) {
      tft.fillRect(j_*16, i*16, 16, 16, colors[MAP.get(j_,i)]);
    }
  }

  if (draw_curr){
    tft.fillRect(7*16, 9*16, 16, 16, colors[MAP.get(7,9)]);

    if (current == 0) {//special for bomb
      tft.fillRect(X*16, Y*16, 16, 16, colors[4]);
      tft.fillRect(X*16+4, Y*16+4, 8, 8, 0xFFFF);
    }
    else tft.fillRect(X*16, Y*16, 16, 16, colors[current]);
  }
  //if ()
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
    //main_loop();
  }
  enter_ |= digitalRead(BUTTON_ENTER);//enter is pressed for a short time
  select_ = digitalRead(BUTTON_SELECT);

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

  if (gamemode == 0) {gamemode0.tick(delta_time);}
  else if (gamemode == 1) {gamemode1.tick(delta_time);}
  else if (gamemode == 2) {gamemode2.tick(delta_time);}
  else gamemode = 0;
  
}//*/