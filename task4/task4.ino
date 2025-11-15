/*
#define BUTTON_PIN 16
#define LED_PIN 0
 
bool button_state = LOW; 
 
void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);
}
 
void loop() {
  button_state = digitalRead(BUTTON_PIN);
  if (button_state == HIGH) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }
}*/