Now that I have a packet structure, as well as acknowledgement packets, the next logical step is packet forwarding, which is crucial in decentralized peer-to-peer networks such as this one.
### Packet Forwarding
Packet forwarding occurs when a device receives a packet not addressed to it, but instead of dropping it, it forwards it. This is very helpful in a situation where device A can reach device B, device B can reach device C, but device A cannot reach device C. With packet forwarding, A will be able to communicate with C.
![Packet forwarding](../99-Attachments/Packet-forwarding-example.svg)
### Issues
If I were to use simple logic for forwarding, such as:
```C++
if (packet.receiver_address != my_address){
	radio.transmit(packet)
}
```
I would run into problems such as:
- **Packet loop** - A packet keeps travelling endlessly between two devices (because they are both forwarding it).
- **Packet duplication** - D receives the same forwarded packet from both B and C, then retransmits both, turning one packet into two.
### Solution
My idea to solve these issues is to add 2 attributes to the Packet class:
- **Packet ID** - Each packet gets its own unique identifier, that way each device can keep a cache of recently seen packets, which would stop loops from happening. However, if the loop is big enough, the device will eventually forget the packet, and I don't want the packet ID cache to fill up too much space. That's where the second new attribute comes in: Time to live.
- **Time to live (TTL)** - The number of hops a packet can do before it is discarded. Each device does TTL-=1 before retransmitting, once it reaches 0, the packet is discarded. This number should probably depend on the size of the network, since I only have 3 devices, I can set it to 1 for now.

The packet ID will be a uint16_t type, so the max ID will be 65535, I think that'll do for now. The TTL will be a uint8_t type, needing a TTL greater than 255 is unrealistic, even if the network grew substantially.
### New Packet Structure

| Bytes | Name             | Type     |
| ----- | ---------------- | -------- |
| 0     | Sender Address   | uint8_t  |
| 1     | Receiver Address | uint8_t  |
| 2-3   | ID               | uint16_t |
| 4     | Type             | uint8_t  |
| 5     | Time to live     | uint8_t  |
| 6..   | Payload          | String   |
Since the ID is 2 bytes, we'll need to serialize and deserialize:
```C++
// Serialization
uint8_t first = data[2] >> 8;
uint8_t second = data[3] & 0xFF;

// Deserialization
packet.ID = (static_cast<uint16_t>(first) << 8) | second;
```
### Seen Packets
Devices need to remember which packets they have already seen, in order to drop duplicates
```C++
struct seenPacket {
	uint8_t Sender_Address;
	uint8_t Receiver_Address;
	uint16_t ID;
	uint8_t type;
};

std::vector<seenPacket> seenPackets;
```
