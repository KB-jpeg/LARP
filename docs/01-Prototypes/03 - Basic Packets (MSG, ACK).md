## Basic Packet Structure
- Sender_ID (Byte 0)
- Receiver_ID (Byte 1)
- ID (Packet number) (Bytes 2, 3)
- type (Byte 4)
- payload (from byte 5 to the end)
##### Packet types
- 0 - MSG
- 1 - ACK
