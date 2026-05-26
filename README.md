# AVR Ultrasonic Distance Meter — ATmega328P + HC-SR04 + 7-Segment Display

Measures distance using an HC-SR04 ultrasonic sensor and displays the result in centimeters on a 4-digit 7-segment display, driven by an ATmega328P (Arduino Uno). Distance is computed from the echo pulse width using timer-based measurement.

[Demo video →](https://youtube.com/your-demo-link-here) <!-- replace with your YouTube link -->

## Hardware

| Component | Notes |
|---|---|
| ATmega328P | Arduino Uno board |
| HC-SR04 | Ultrasonic distance sensor — Trig on PD4, Echo on PD3 |
| 7-segment display | Common-cathode 4-digit, multiplexed via shift registers or direct GPIO |

## How It Works

1. A 10 µs trigger pulse on `TRIG_PIN` fires the HC-SR04
2. The echo pin goes HIGH for a duration proportional to the round-trip time
3. Timer1 (prescaler 1024) measures the echo pulse width in clock cycles
4. Distance is computed:
   ```
   distance_cm = echo_cycles * (1 / (F_CPU / 1024)) * 17150
                ≈ echo_cycles * 1.098   (at 16 MHz, prescaler 1024)
   ```
5. The result is displayed on the 7-segment display with multiplexed digit scanning

## Files

| File | Description |
|---|---|
| `Lab8_3.c` | Complete firmware source |
| `makefile` | Build and flash configuration |
| `main.hex` | Pre-compiled firmware — flash directly without a toolchain |

## Build & Flash

**Requirements:** `avr-gcc`, `avr-libc`, `avrdude`

```bash
make          # compiles Lab8_3.c to main.hex
make flash    # flashes via avrdude (Arduino bootloader / USBasp)
```

Or flash the pre-compiled `main.hex`:
```bash
avrdude -c arduino -p atmega328p -P /dev/ttyUSB0 -b 115200 -U flash:w:main.hex:i
```

## Measurement Range

- Minimum: ~2 cm (HC-SR04 hardware limit)
- Maximum: ~400 cm
- Accuracy: ±3 mm at close range, degrades slightly beyond 2 m

## Context

ECE-231 lab project, UMass Amherst. Makefile template by Prof. D. McLaughlin.
