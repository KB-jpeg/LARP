void setup() {
  Serial.begin(115200);
  pinMode(35, OUTPUT);
}

void loop() {
  if (Serial.available() > 0) {
    String text = Serial.readStringUntil('\n');
    if (text == "on"){
      digitalWrite(35, HIGH);
      Serial.println("Turning LED on");
    } else if (text == "off"){
      digitalWrite(35, LOW);
      Serial.println("Turning LED off");
    } else if (text == "toggle"){
      digitalWrite(35, !(digitalRead(35)));
    } else if (text == "uptime"){
      int time = millis();
      Serial.print(time);
      Serial.println("ms");
    } else {
      Serial.println("Unknown input: "+text);
    }
  }
}
