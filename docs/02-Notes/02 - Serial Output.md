Serial communication allows the ESP32 and my PC to communicate through the USB cable connection.
#### Functions
```C++
Serial.begin(115200); // Initializes serial communication with a baud rate of 115200 signal changes per second (for this type of connection, that corresponds 115200 bits per second)

Serial.print("Hello"); // Send text or value to device (my PC in this case)

Serial.println("Hello"); // Same thing but adds a newline at the end

millis(); // Returns the number of milliseconds since the program started running
```
