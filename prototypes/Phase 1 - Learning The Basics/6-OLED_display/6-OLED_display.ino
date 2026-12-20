#include "HT_SSD1306Wire.h"

SSD1306Wire oled(0x3c, 500000, 17, 18, GEOMETRY_128_64, 21);

int x = 63;
int y = 31;

int vx = 1;
int vy = 2;

void setup() {
  Serial.begin(115200);
  pinMode(36, OUTPUT);
  digitalWrite(36, LOW);
  delay(100);

  oled.init();

}

void loop() {
  oled.clear();
  oled.fillRect(x, y, 3, 3);
  x+=vx;
  y+=vy;
  oled.display();
  delay(10);

  if (x<0 || x>125){
    vx=-vx;
  }
  if (y<0 || y>61){
    vy=-vy;
  }

}
