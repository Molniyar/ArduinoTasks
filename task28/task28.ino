/*#define BUTTON_PIN 0
 
bool button_state = LOW;
bool button_old_state = LOW;
 
int segments[7] = {14, 13, 4, 5, 12, 16, 15}; // ABCDEFG
 
int digits[10][7] = {
    {1, 1, 1, 1, 1, 1, 0}, // 0
    {0, 1, 1, 0, 0, 0, 0}, // 1
    {1, 1, 0, 1, 1, 0, 1}, // 2
    {1, 1, 1, 1, 0, 0, 1}, // 3
    {0, 1, 1, 0, 0, 1, 1}, // 4
    {1, 0, 1, 1, 0, 1, 1}, // 5
    {1, 0, 1, 1, 1, 1, 1}, // 6
    {1, 1, 1, 0, 0, 0, 0}, // 7
    {1, 1, 1, 1, 1, 1, 1}, // 8
    {1, 1, 1, 1, 0, 1, 1}, // 9
};
 
void draw_digit(int digit) {
  for (int i = 0; i < 7; i++) {
    if (digits[digit][i]) digitalWrite(segments[i], HIGH);
    else digitalWrite(segments[i], LOW); 
  } 
}
 
void setup() {
  for (int i = 0; i < 7; i++){
    pinMode(segments[i], OUTPUT); 
  }
  pinMode(BUTTON_PIN, INPUT);
  draw_digit(0); 
}
 
void loop() {
  button_state = digitalRead(BUTTON_PIN);
  if (button_state == LOW and button_old_state == HIGH) {
    draw_digit(random(1, 7));
  }
  button_old_state = button_state;
}*/