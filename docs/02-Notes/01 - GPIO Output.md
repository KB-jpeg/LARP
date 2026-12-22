#### Functions
```C++
pinMode(pin, mode); // Configures what a GPIO is supposed to do.
pinMode(35, OUTPUT); // Pin 35 will be used to output an eletrical signal.

digitalWrite(pin, value); // Changes the digital output of a GPIO
digitalWrite(35, HIGH); // Turn GPIO 35 on
digitalWrite(35, LOW); // Turn GPIO 35 off

digitalRead(pin); // Returns the value of a GPIO (HIGH/LOW)
digitalRead(35); // Returns the value of GPIO 35

delay(milliseconds); // Pauses the program for a specified amount of time (in ms)
delay(1000); // Pauses the program for 1 second
```
#### Dev Board Pinout
![[heltec_wifi_lora_32_V3-pinout-high-resolution.jpg]]
