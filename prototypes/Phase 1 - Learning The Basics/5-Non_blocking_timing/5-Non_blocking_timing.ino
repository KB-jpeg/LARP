bool original_state;
bool previous_state;
int start_time;

void setup() {
  Serial.begin(115200);
  pinMode(35, OUTPUT);
  pinMode(0, INPUT_PULLUP);
  original_state = digitalRead(0);
  previous_state = digitalRead(0);
}

void loop() {
  bool current_state = digitalRead(0);
  if (millis() - start_time >= 30){
    previous_state = current_state;
    start_time = millis();
  } else {
    if (original_state != current_state){
      original_state = current_state;
      start_time = millis();
    }
  }
  previous_state = current_state;
}
