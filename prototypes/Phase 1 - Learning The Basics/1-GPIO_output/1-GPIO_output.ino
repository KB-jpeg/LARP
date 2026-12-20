void blink(int times, int interval);


void setup() {
  pinMode(35, OUTPUT);
  blink(, 500);
}


void loop() {
  
}

void blink(int times, int interval){
  for (int i=0; i<times; i++){
    digitalWrite(35, HIGH);
    delay(interval);
    digitalWrite(35, LOW);
    delay(interval);
  }
}
