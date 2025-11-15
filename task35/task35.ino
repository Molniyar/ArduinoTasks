/*#include <LCDI2C_Multilingual.h>
 
#define ENC_A 13
#define ENC_B 12  
#define DEFAULT_I2C_ADDR 0x27 // Или 0x27 в зависимости от твоей платы IoT
 
LCDI2C_Generic lcd(DEFAULT_I2C_ADDR, 16, 2); 
 
bool states[4][2] = {
  {0,0},
  {1,0},
  {1,1},
  {0,1}
};
 
bool value_a = 0;
bool value_b = 0;
 
int count = 0;
int state = 0;
int state_old = 0;
 
void printLcd(int number) {
  lcd.clear();
  lcd.print(number);
}
 
int index(bool a, bool b){
  for (int i = 0; i < 4; i++){
    if (states[i][0] == a and states[i][1] == b) {
      return i;
    }
  }
  return -1;
}
 
void setup() {
  Serial.begin(9600);
  lcd.init(); 
  lcd.setBacklight(0); 
  pinMode(ENC_A, INPUT);
  pinMode(ENC_B, INPUT);         
}
 
void loop() {   
  value_a = digitalRead(ENC_A);
  value_b = digitalRead(ENC_B);
 
  state = index(value_a, value_b);
 
  if ((state - state_old == 1) or (state == 0 and state_old == 3)) {
    count++;
    Serial.println("+");
    printLcd(count);
    state_old = state;
  }
  else if ((state - state_old == -1)  or (state == 3 and state_old == 0)) {
    count--;
    Serial.println("-");
    printLcd(count);
    state_old = state;
  }
}*/