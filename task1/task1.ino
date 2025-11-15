
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);  
}
 
void loop() {
  digitalWrite(LED_BUILTIN, LOW);  
  delay(1000);                      
  digitalWrite(LED_BILTIN, HIGH);  
  delay(1000);
}