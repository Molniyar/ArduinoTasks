/*
#define BUTTON_PIN 16
#define LED_PIN 0
 
bool button_state = LOW;
bool button_old_state = LOW;
bool led_state = LOW; 
 
void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);
}
 
void loop() {
  button_state = digitalRead(BUTTON_PIN);
  if (button_old_state != button_state and button_state == 1) {
    if (led_state) {
      digitalWrite(LED_PIN, LOW);
      led_state = LOW;
    } else {
      digitalWrite(LED_PIN, HIGH);
      led_state = HIGH;
    }
  }
  button_old_state = button_state;
}*/