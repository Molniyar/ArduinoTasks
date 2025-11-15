/*
#define LED_PIN 15
 
void setup() {
  pinMode(LED_PIN, OUTPUT); 
  analogWriteFreq(200);
  analogWriteRange(1024);
}
 
void pulse(int led_pin, int time_ms) {
  for (int i = 0; i < 20; i++) {
    analogWrite(led_pin, int(sin(i / 10.0 * PI) * 500 + 500));
    delay(time_ms);
  }
}
 
void loop() {
  pulse(LED_PIN, 20);
}*/