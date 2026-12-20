#include <RadioLib.h>
#include "SSD1306Wire.h"

SX1262 radio = new Module(8, 14, 12, 13);
SSD1306Wire oled(0x3c, 17, 18, GEOMETRY_128_64, I2C_ONE, 400000);

int init_state;
int state_receiving =-1;
String message;
unsigned long flash_timer;

volatile bool packet_received = false;

void IRAM_ATTR onReceive() {
  packet_received = true;
}

void setup() {
  Serial.begin(115200);

  pinMode(0, INPUT_PULLUP);
  pinMode(35, OUTPUT);
  digitalWrite(35, LOW);

  pinMode(36, OUTPUT);
  digitalWrite(36, LOW);

  SPI.begin(9, 11, 10, 8);

  radio.tcxoVoltage = RadioLibTCXOVoltage_t::Voltage1V8;

  ConfigLoRa_t config;

  config.frequency = 868300000;
  config.bandwidth = 125000;
  config.spreadingFactor = 12;
  config.codingRate = 5;
  config.syncWord = 0x12;
  config.power = 2;
  config.preambleLength = 8;

  init_state = radio.begin(config);
  if (init_state == RADIOLIB_ERR_NONE) {
    radio.setDio2AsRfSwitch(true);
    radio.setDio1Action(onReceive);
    state_receiving = radio.startReceive();
  }

  pinMode(21, OUTPUT);
  digitalWrite(21, LOW);
  delay(20);
  digitalWrite(21, HIGH);
  delay(20);

  oled.init();  

}

void loop() {
  if (init_state != RADIOLIB_ERR_NONE) {
    Serial.println("Initialization failed.");
    return;
  }

  if (state_receiving == 0){
    if (packet_received){
      packet_received = false;
      String message;
      int state = radio.readData(message);
      if (state == 0) {
        float rssi = radio.getRSSI();
        float snr = radio.getSNR();
        digitalWrite(35, HIGH);
        oled.clear();
        oled.setFont(ArialMT_Plain_10);
        oled.drawStringMaxWidth(0, 0, 128, message);
        oled.drawString(0, 43, "RSSI: "+String(rssi)+" dBm");
        oled.drawString(0, 53, "SNR: "+String(snr)+" dB");
        oled.display();
        flash_timer = millis();
        Serial.println(message);
      } else {
        Serial.println("Error reading packet");
      }
      state_receiving = radio.startReceive();
    }
  }

  if (Serial.available()) { // if there is data waiting in the Serial Monitor
    radio.clearDio1Action();
    message = Serial.readStringUntil('\n'); // Read data until newline character
    Serial.println("Sending message: "+message);
    int transmit_state = radio.transmit(message); // Transmit the data over radio
    Serial.println("Transmission state: "+String(transmit_state));
    state_receiving = radio.startReceive(); // Go back to receiving mode right after transmitting
    radio.setDio1Action(onReceive);
  }

  if (millis() - flash_timer > 300) {
    digitalWrite(35, LOW);
  }

}
