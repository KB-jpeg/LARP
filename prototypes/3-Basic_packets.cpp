#include <RadioLib.h>
#include "SSD1306Wire.h"
#include <cstdint>
#include <string>
#include <vector>

SX1262 radio = new Module(8, 14, 12, 13);
SSD1306Wire oled(0x3c, 17, 18, GEOMETRY_128_64, I2C_ONE, 400000);

const uint8_t my_address = 2;
int init_state;
int state_receiving =-1;
unsigned long flash_timer;

volatile bool packet_received = false;

void IRAM_ATTR onReceive() {
  packet_received = true;
}

class Packet{
  public:
    uint8_t Sender_Address;
    uint8_t Receiver_Address;
    uint8_t type;
    String payload;
};

std::vector<uint8_t> serializePacket(Packet packet){
  std::vector<uint8_t> data;

  data.push_back(packet.Sender_Address);
  data.push_back(packet.Receiver_Address);
  data.push_back(packet.type);

  for (int i=0; i<packet.payload.length(); i++){
    data.push_back(packet.payload[i]);
  }

  return data;
}

Packet deserializePacket(std::vector<uint8_t> data){
  Packet packet;

  packet.Sender_Address = data[0];
  packet.Receiver_Address = data[1];
  packet.type = data[2];

  for (int i=3; i<data.size(); i++){
    packet.payload += static_cast<char>(data[i]);
  }

  return packet;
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

  oled.flipScreenVertically(); // Don't even ask bruh

}

void loop() {
  if (init_state != RADIOLIB_ERR_NONE) {
    Serial.println("Initialization failed.");
    return;
  }

  if (state_receiving == 0){
    if (packet_received){
      packet_received = false;
      size_t length = radio.getPacketLength();
      std::vector<uint8_t> data(length);
      int state = radio.readData(data.data(), data.size());
      if (state == 0) {
        Packet packet = deserializePacket(data);
        
        if (packet.Receiver_Address == my_address){ // Check that the packet is addressed to this device
          if (packet.type == 0){ // MSG Packet type
            // Receive packet
            digitalWrite(35, HIGH);
            oled.clear();
            oled.setFont(ArialMT_Plain_10);
            oled.drawStringMaxWidth(0, 0, 128, packet.payload.c_str());
            oled.display();
            flash_timer = millis();

            // Debug info printed to the Serial Monitor
            Serial.println(packet.Sender_Address);
            Serial.println(packet.Receiver_Address);
            Serial.println(packet.payload);

            // Send ACK packet back
            radio.clearDio1Action();

            Packet ACKpacket;
            ACKpacket.Sender_Address = my_address;
            ACKpacket.Receiver_Address = packet.Sender_Address;
            ACKpacket.type = 1;

            std::vector<uint8_t> data = serializePacket(ACKpacket);
            int transmit_state = radio.transmit(data.data(), data.size());

            radio.setDio1Action(onReceive);
          } else if (packet.type == 1){  
            oled.drawLine(2, 58, 5, 61);
            oled.drawLine(5, 61, 10, 53);
            oled.display();
          }
        } else {
          digitalWrite(35, HIGH); // I'll use the flash for dropped packets for now, just to visually see them reach all the devices
          flash_timer = millis();
        }

      } else {
        Serial.println("Error reading packet");
      }
      state_receiving = radio.startReceive();
    }
  }

  if (Serial.available()) { // if there is data waiting in the Serial Monitor
    radio.clearDio1Action();
    
    Packet packet;
    packet.Sender_Address = my_address;
    packet.type = 0;

    // Expected input in Serial Monitor: 1|Hello

    packet.Receiver_Address = Serial.readStringUntil('|').toInt(); // Read the address

    packet.payload = Serial.readStringUntil('\n'); // Read data until newline character

    Serial.println("Sending message: "+packet.payload);
    std::vector<uint8_t> data = serializePacket(packet);
    int transmit_state = radio.transmit(data.data(), data.size()); // Transmit the data over radio
    Serial.println("Transmission state: "+String(transmit_state));
    radio.setDio1Action(onReceive); // Go back to receiving mode right after transmitting
    state_receiving = radio.startReceive();
  }

  if (millis() - flash_timer > 300) {
    digitalWrite(35, LOW);
  }

  oled.drawString(123, 53, String(my_address).c_str());
  oled.display();

}
