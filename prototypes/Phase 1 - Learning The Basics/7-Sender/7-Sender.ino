

#include <RadioLib.h>
#include "HT_SSD1306Wire.h"

SX1262 radio = new Module(8, 14, 12, 13);
SSD1306Wire oled(0x3c, 500000, 17, 18, GEOMETRY_128_64, 21);

int init_state;
int message_display_time;
String message;
bool previously_pressed = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("LARP - BOARD 2");
  
  pinMode(0, INPUT_PULLUP);

  pinMode(36, OUTPUT);
  digitalWrite(36, LOW);

  SPI.begin(9, 11, 10, 8);

  radio.tcxoVoltage = RadioLibTCXOVoltage_t::Voltage1V8;

  ConfigLoRa_t config;

  config.frequency = 868300000;
  config.bandwidth = 125000;
  config.spreadingFactor = 7;
  config.codingRate = 5;
  config.syncWord = 0x12;
  config.power = 2;
  config.preambleLength = 8;

  init_state = radio.begin(config);
  if (init_state == RADIOLIB_ERR_NONE) {
    radio.setDio2AsRfSwitch(true);
  }

  oled.init();

}

void loop() {
  if (init_state == RADIOLIB_ERR_NONE) {
    if (digitalRead(0) == 1 && previously_pressed == 1)  {
      String message = String(millis());
      radio.transmit(message);
      previously_pressed = 0;
    } else if (digitalRead(0) == 0) {
      previously_pressed = 1;
    }
  }
}
