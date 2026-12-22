#### Functions
```C++
Serial.available(); // Returns the number of bytes waiting to be read in the receive buffer

Serial.read(); // Reads and removes the first byte from the buffer

Serial.readStringUntil('\n'); // Reads characters in the buffer until it reaches a specified character or timeout. A string is returned (excluding the terminated character)

message.trim(); // Removes whitespace from the beginning and end of an Arduino String
```
