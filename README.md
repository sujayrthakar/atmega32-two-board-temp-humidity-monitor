# Two-Board ATmega32 Temperature and Humidity Monitor

One ATmega32 reads a DHT22 sensor and sends the values over UART to a second ATmega32, which shows them on a 16x2 LCD.

![Final perfboard build](images/perfboard.jpg)

## Components
- 2 × ATmega32A (DIP-40)
- DHT22 sensor
- 16x2 LCD (RG1602A)
- Potentiometer (LCD contrast)
- LEDs with 330 Ω resistors
- 220 Ω resistor (LCD backlight)
- Perfboard, DIP-40 sockets, connecting wires
- Regulated 5 V supply
- Arduino Uno (used as ISP programmer) and 22 µF capacitor

## How it works
1. Board 1 reads the DHT22 about every 2 seconds.
2. It sends a text packet at 4800 baud, for example `$T:30.8,H:64.9*5A`. The two characters after `*` are an XOR checksum.
3. Board 2 verifies the checksum and shows the readings on the LCD.
4. If no valid packet arrives for 5 seconds, the LCD shows `No new data / Check UART`.

| LED signal | Meaning |
|---|---|
| Board 1: one short blink | Reading sent |
| Board 1: three quick blinks | Sensor error |
| Board 2: short blink | Valid packet received |
| Board 2: long blink | Corrupted packet |

The final perfboard has one status LED. Both can be fitted as in the breadboard version.

## Connections
Pin numbers are physical DIP-40 pins.

**Both chips:** 5 V to pins 10 and 30, GND to pins 11 and 31. Both run on the internal 8 MHz oscillator. A 0.1 µF capacitor across pins 10 and 11 is recommended (not fitted on this perfboard).

**Board 1 (sensor)**
| ATmega32 pin | Connected to |
|---|---|
| 1 (PB0) | DHT22 DATA (10 kΩ pull-up for a bare 4-pin sensor) |
| 3 (PB2) | 330 Ω, then LED to GND |
| 15 (TXD) | Board 2 pin 14 (RXD) |

**Board 2 (display)**
| ATmega32 pin | Connected to |
|---|---|
| 14 (RXD) | Board 1 pin 15 |
| 3 (PB2) | 330 Ω, then LED to GND |
| 22, 23 | LCD RS, E |
| 18 to 21 | LCD D4 to D7 |

**LCD power:** VSS, RW and K to GND. VDD to 5 V. A to 5 V through 220 Ω. V0 to the potentiometer's middle leg, with its outer legs on 5 V and GND.

## Programming
1. Upload `ArduinoISP` to the Uno, then fit the 22 µF capacitor between its RESET and GND.
2. Connect Uno D11, D12, D13, D10 to ATmega32 pins 6, 7, 8, 9, plus 5 V and GND.
3. In the Arduino IDE with MightyCore, select ATmega32, internal 8 MHz, and Arduino as ISP.
4. Run **Burn Bootloader** once per chip to set the fuses.
5. Use **Upload Using Programmer** for each sketch.

Libraries: Adafruit DHT sensor library, LiquidCrystal.

## Breadboard testing
![Board 1 test](images/board1-test.jpg)
![Both boards without LCD](images/both-boards-test.jpg)
![Complete breadboard prototype](images/breadboard-full.jpg)

## Code
- [Board1_DHT22.ino](Board1_DHT22/Board1_DHT22.ino)
- [Board2_LCD.ino](Board2_LCD/Board2_LCD.ino)

## Report
[Project report](docs/report.pdf)
