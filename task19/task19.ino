/*#define ACD_PIN A0 
#define LED_PIN 16 
 
int value = 0;          
 
void setup() {
  pinMode(LED_PIN, OUTPUT);           
}
 
void loop(){   
  value = analogRead(ACD_PIN);
  if (value < 600) digitalWrite(LED_PIN, HIGH);
  else digitalWrite(LED_PIN, LOW);
  delay(200);            
}