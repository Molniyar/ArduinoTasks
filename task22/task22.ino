/*#define SPEAKER_PIN 15
 
int tones[8] = {262, 294, 330, 349, 392, 440, 494, 523};
 
enum {c, d, e, f, g, a, b, C};
 
void setup() {
  pinMode(SPEAKER_PIN, OUTPUT); 
  analogWriteRange(1024);
  analogWrite(SPEAKER_PIN, 512);
}
 
void loop() {
  analogWriteFreq(tones[c]);
  delay(1000);                      
  analogWriteFreq(tones[f]); 
  delay(1000);
  analogWriteFreq(tones[b]); 
  delay(1000);
}*/