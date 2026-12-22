The ESP32 communicates with the radio transceiver via SPI (Serial Peripheral Interface). I will be using the RadioLib library to handle the low level communication between the ESP32 and radio chip.
#### Factors for Radio Data Transmission
- Frequency - Where in the radio spectrum the data is transmitted
- Bandwidth (BW) - How much spectrum the signal occupies
- Spreading factor (SF) - Transmission speed vs sensitivity
- Coding rate (CR)
- TX power - Strength of the signal
- Preamble
- Sync word
#### Initialization
```C++
#include <RadioLib.h> // Import the RadioLib library

SX1262 radio = new Module(8, 14, 12, 13);
/*
GPIO 8 - NSS, Selects the radio chip for communication
GPIO 12 - RESET, Resets the radio chip
GPIO 13 - BUSY, Indicates whether the radio is busy
GPIO 14 - DIO1, Notifies the ESP32 of radio events
*/

void setup() {
	Serial.begin(115200);
	
    SPI.begin(9, 11, 10, 8);
    radio.tcxoVoltage = RadioLibTCXOVoltage_t::Voltage1V8;
    ConfigLoRa_t config;
	
    config.frequency = 868300000; // Frequency in Hz
    config.bandwidth = 125000; // Bandwidth in Hz
    config.spreadingFactor = 7;
    config.codingRate = 5;
    config.syncWord = 0x12;
    config.power = 2;
    config.preambleLength = 8;
    
    int state = radio.begin(config);
	
	Serial.println(state);
	
	if (state == RADIOLIB_ERR_NONE) {
		radio.setDio2AsRfSwitch(true);
	}
}

```
#### Functions
```C++
radio.transmit("Hello");

radio.receive();

radio.getRRSI(); // Returns the received signal strength in dBm

radio.getSNR();
```
