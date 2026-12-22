```C++
uint16_t value = 0x1234;
```

```
  00010010   00110100
      0x12       0x34
    Byte 1     Byte 2
```

### Splitting an integer
```C++
uint8_t first = value >> 8;
uint8_t second = value & 0xFF;
```

### Reconstructing an integer
```C++
uint16_t value = (static_cast<uint16_t>(first) << 8) | second;
```
