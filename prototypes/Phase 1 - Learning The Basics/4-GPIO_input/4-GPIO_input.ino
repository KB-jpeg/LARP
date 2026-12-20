bool read_previous;
int press_time;
bool pressed;

void setup() {
  pinMode(0, INPUT_PULLUP);
  pinMode(35, OUTPUT);
  Serial.begin(115200);
  read_previous = digitalRead(0);
}

void loop() {
  bool read_current = digitalRead(0);
  if (read_previous && !read_current){ // Detect pressed
    press_time = millis();
    pressed = 1;
  }
  if (!read_previous && read_current && pressed){
    Serial.println(millis()-press_time);
    pressed = 0;
  }

  read_previous = read_current;
}

