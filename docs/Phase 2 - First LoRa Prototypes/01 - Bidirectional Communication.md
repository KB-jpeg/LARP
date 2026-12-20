The goal is to have identical firmware running on both boards, allowing either device to transmit or receive messages. The radio chip can transmit and receive, but it cannot do both simultaneously. The devices should stay in receiving mode and temporarily switch to transmission mode when sending a message.
#### Callback
A function that you provide to another function or library, allowing it to execute it when something happens.
```C++
volatile bool packet_received = false; // The "volatile" keyword tells the compiler the variable may change unexpectedly, outside normal program flow.

void IRAM_ATTR onReceive() { // The IRAM_ATTR keyword places the function in the ESP32's internal instructions RAM, suitable for interrupt handling.
	packet_recevied = true;
}
```
#### Functions
```C++
radio.setPacketReceivedAction(onReceive); // Registers callback function "onReceive"

radio.startReceive(); // Puts radio into receiving mode without blocking the flow of the program

int state = radio.startReceive(); // Returns without waiting for a packet

radio.readData(message); // Retrieves the received data
```
