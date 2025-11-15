/*int segments[7] = {14, 13, 4, 5, 12, 16, 15}; // ABCDEFG
 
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
 
void draw_time(int digit) {
  for (int i = 0; i < 7; i++) {
    if (digits[digit][i]) digitalWrite(segments[i], HIGH);
    else digitalWrite(segments[i], LOW); 
  } 
}
 
void setup() {
  for (int i = 0; i < 7; i++){
    pinMode(segments[i], OUTPUT); 
  } 
}
 
void loop() {
  for (int i = 0; i < 10; i++) {
    draw_time(i);
    delay(1000); 
  }  
}*/