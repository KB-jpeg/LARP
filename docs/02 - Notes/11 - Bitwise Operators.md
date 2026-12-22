
| Operator            | Name        | Purpose                        |
| ------------------- | ----------- | ------------------------------ |
| `&`                 | AND         | Extract or clear specific bits |
| <code>&#124;</code> | OR          | Combine or set bits            |
| `^`                 | XOR         | Toggle bits                    |
| `~`                 | NOT         | Invert bits                    |
| `<<`                | Left shift  | Move bits left                 |
| `>>`                | Right shift | Move bits right                |

### Bitwise AND
A resulting bit is only 1 when both corresponding inputs are 1.
```C++
uint8_t a = 0b11010110;
uint8_t b = 0b00001111;

uint8_t result = a & b;
```

```
  11010110
& 00001111
----------
  00000110
```
### Bitwise OR
A resulting bit is 1 if any of the corresponding inputs are 1.
```C++
uint8_t a = 0b10100000;
uint8_t b = 0b00000101;

uint8_t result = a | b;
```

```
  10100000
& 00000101
----------
  10100101
```
### Bit shifting
Moves bits by a specified number of positions.
```
uint8_t x = 0b00000101;

uint8_t a = x << 2;
uint8_t b = x >> 2;
```

```
a = 00010100
b = 00000001
```
