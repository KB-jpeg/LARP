#include <RadioLib.h>
#include "HT_SSD1306Wire.h"

SX1262 radio = new Module(8, 14, 12, 13);
SSD1306Wire oled(0x3c, 500000, 17, 18, GEOMETRY_128_64, 21);

int init_state;
int message_display_time;
String message;

void setup() {
  Serial.begin(115200);
  
  pinMode(0, INPUT_PULLUP);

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
    radio.receive(message);
    float rssi = radio.getRSSI();
    float snr = radio.getSNR();

    oled.clear();

    oled.setFont(ArialMT_Plain_10);
    oled.drawString(0, 0, "Message:");
    
    oled.setFont(ArialMT_Plain_16);
    oled.drawString(0, 12, message);

    oled.setFont(ArialMT_Plain_10);
    oled.drawString(0, 30, "RRSI: "+String(rssi)+" dBm");
    oled.drawString(0, 42, "SNR: "+String(snr)+" dB");


    oled.display();

  }
}

