/*
#define LED_PIN_B 15
#define LED_PIN_G 14
#define LED_PIN_R 13
 
void setup() {
  pinMode(LED_PIN_B, OUTPUT); 
  pinMode(LED_PIN_G, OUTPUT);
  pinMode(LED_PIN_R, OUTPUT);
  analogWriteFreq(500);
  analogWriteRange(1024);
  analogWrite(LED_PIN_B, 1023);
  analogWrite(LED_PIN_G, 1023);
  analogWrite(LED_PIN_R, 1023);
}
 
void loop() {
  for (int i = 0; i < 100; i++) {
    analogWrite(LED_PIN_B, int(sin(i / 50.0 * PI) * 500 + 500));
    analogWrite(LED_PIN_G, int(sin(i / 75.0 * PI) * 500 + 500));
    analogWrite(LED_PIN_R, int(sin(i / 25.0 * PI) * 500 + 500));
    delay(30);
  }
}*/