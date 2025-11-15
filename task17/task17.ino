/*
#define ACD_PIN A0   
 
int value = 0;  
int myPins[6] = {5, 12, 13, 14, 15, 16};
 
void ledOff() {
  for (int i = 0; i < 6; i++) {
    digitalWrite(myPins[i], LOW);
  }
}
 
void ledOn(int count) {
  for (int i = 0; i < count; i++) {
    digitalWrite(myPins[i], HIGH);
  }
}
 
void setup() {
  for (int i = 0; i < 6; i++) {
    pinMode(myPins[i], OUTPUT);
  }          
}
 
void loop() {   
  value = analogRead(ACD_PIN);
  ledOff();
 
  if (value > 850) ledOn(6);
  else if (value > 680) ledOn(5);
  else if (value > 510) ledOn(4);
  else if (value > 340) ledOn(3);
  else if (value > 170) ledOn(2);
  else ledOn(1);         
}*/