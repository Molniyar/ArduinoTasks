/*
#define SPEAKER_PIN 15
#define ACD_PIN A0
 
int value = 0;
 
void setup() {
  pinMode(SPEAKER_PIN, OUTPUT); 
  analogWriteRange(1024);
  analogWrite(SPEAKER_PIN, 512);
}
 
void loop() {
  value = analogRead(ACD_PIN);
  analogWriteFreq(value);
}*/