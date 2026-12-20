void setup() {
  Serial.begin(115200);
  pinMode(35, OUTPUT);
}

void loop() {
  digitalWrite(35, HIGH);
  Serial.println("LED ON");
  delay(500);
  digitalWrite(35, LOW);
  Serial.println("LED OFF");
  delay(500);
}
