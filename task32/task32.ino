/*#define ACD_PIN A0   
 
const int Bcoef = 3950;
const int R1 = 10000;
const int Rtnom = 10000;
const float T0 = 273.15;
 
int value = 0;
float R2 = 0.0;
float temp = 0.0;
 
void setup() {
  Serial.begin(9600);           
}
 
void loop() {   
  value = analogRead(ACD_PIN);
 
  R2 = (-R1 * value) / (value - 1023);
 
  temp = 1 / (log(R2 / Rtnom) / Bcoef + 1/(25 + T0)) - T0;
 
  Serial.println(temp); 
  delay(500);            
}//*/