# Long-Range Autonomous Radio Protocol (LARP)

LARP is an experimental long-range wireless communication project built on LoRa technology.
The goal is to develop a secure decentralized messaging network.

## Hardware
- Heltec WiFi LoRa 32 V3 (ESP32-S3, SX1262, OLED display)

## Development environment
- C++
- Platform IO
- RadioLib

## Repository Structure
| Directory   | Description                                   |
| ----------- | --------------------------------------------- |
| src/        | Main firmware source code                     |
| include/    | Header files                                  |
| lib/        | Project-specific libraries                    |
| test/       | Testing and experimental code                 |
| docs/       | Technical documentation and development notes |
| prototypes/ | Earlier Arduino-based prototypes              |

## Building
Open the repository in VS Code with the PlatformIO extension installed, or build using the PlatformIO CLI:
```
pio run
```

## Project Status
LARP is currently in early development. Existing prototypes demonstrate basic LoRa communication, while the main firmware is being developed into a more structured communication protocol.
