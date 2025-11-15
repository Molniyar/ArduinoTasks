/*#define SPEAKER_PIN 15
 
int tones[8] = {262, 294, 330, 349, 392, 440, 494, 523};
 
enum Note {c, d, e, f, g, a, b, C};
 
struct Sound {
  int note;
  int length;
}; 
 
const int tempo = 2000; 
 
Sound melody[8] = {{a, 8}, {b, 2}, {c, 1}, {d, 8}, {e, 3}, {f, 4}, 
{g, 6}, {C, 8}};
 
void setup() {
  pinMode(SPEAKER_PIN, OUTPUT); 
  analogWriteRange(1024);;
}
 
void loop() {
  for (int i = 0; i < 8; i++){
    analogWrite(SPEAKER_PIN, 512);
    analogWriteFreq(tones[melody[i].note]);
    delay(tempo / melody[i].length);
    analogWrite(SPEAKER_PIN, 0);
    delay(tempo / melody[i].length / 4);
  }
}*/