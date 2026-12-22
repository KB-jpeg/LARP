The ESP32 communicates with the display using I²C, which uses two signal lines:
- SDA - Data
- SCL - Clock signal, for synchronizing communication
#### Initialization
```C++
#include "HT_SSD1306Wire.h" // Import the library for communicating with the chip.

SSD1306Wire oled(0x3c, 500000, 17, 18, GEOMETRY_128_64, 21);
/*
0x3c - I²C address of the display
500 000 - Communication clock frequency (in Hz)
17 - GPIO used for SDA
18 - GPIO used for SCL
GEOMETRY_128_64 - Display resolution
21 - Display reset pin
oled - Object, instance of the SSD1306Wire class
*/
void setup() {
	pinMode(36, OUTPUT); // GPIO 36 controls the display's power supply
	digitalWrite(36, LOW); // Setting this to LOW enables power. Very counterintuitive
	delay(100); // Delay to allow it to initialize I think

	oled.init(); // Initialize the oled
}
```
#### Functions
```C++
oled.drawString(x, y, "Hello"); // Draws text at the specified coordinates

oled.display(); // Pushes drawn content to the physical display

oled.clear(); // Clears the drawing buffer

oled.setFont(ArialMT_Plain_10); // Change the font size (10, 16, 24)

oled.drawRect(x, y, width, height) // Draws a rectangular outline

oled.fillRect(x, y, width, height) // Draws a filled outline

oled.setPixel(x, y) // Draws an individual pixel
```
#### Display corner coordinates
The top left corner is 0, 0
The top right corner is 127, 0
The bottom right corner is 127, 63
The bottom left corner is 0, 63
