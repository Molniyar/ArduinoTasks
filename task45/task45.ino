/*#define LED_PIN 0
 
class Button {
  private:
    int pin;
    bool pressState;
    bool oldState;
 
  public: 
    Button(int _pin, bool _pressState) {
      pin = _pin;
      pinMode(pin, INPUT);
      pressState = _pressState;
      oldState = not _pressState;
    }
 
    bool onPress() {
      bool state = digitalRead(pin);
      if (state != oldState){
        oldState = state;
        if (state == pressState) return true;
      }
      return false;
    }
}; 
 
Button btn(16, HIGH);
 
void setup() {
  pinMode(LED_PIN, OUTPUT);
}
 
void loop() {
  if (btn.onPress()) {
    digitalWrite(LED_PIN, HIGH);
    delay(1000);
    digitalWrite(LED_PIN, LOW);
  }
}//*/