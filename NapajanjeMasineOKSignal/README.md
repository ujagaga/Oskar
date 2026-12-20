# Napajanje mašine – OK signal

Firmware for a Digispark (ATtiny85) that gives a "mains OK" signal for a machine.
It watches 220V mains through an EL817 optocoupler and drives an output pin
that goes LOW once mains is lost. See `Schematic.png`.

## Behaviour

| Pin | Role |
|-----|------|
| P1 (PB1) | `OUT` – OK signal output (also drives the onboard LED) |
| P3 (PB3) | Mains sense – EL817 collector, internal pull-up enabled |

1. At power-up P1 is LOW for 1 s, then goes HIGH.
2. While mains is present, the optocoupler (half-wave, anti-parallel diode)
   pulls P3 LOW once every 20 ms.
3. If P3 stays HIGH for 100 ms without a break, mains is considered lost and P1 goes LOW.
4. P1 stays LOW (latched) until the 12V supply is removed and restored,
   even if mains comes back.

## Hardware

- Supply: +12V → `VIN`, ground → `GND`.
- The Digispark has a 1.5 kΩ pull-up and 3.6V zener on P3 (USB D−); the
  EL817 sinks about 3 mA against it, which is fine.

## Programming

The micronucleus USB bootloader has been removed so the firmware starts
immediately at power-up. Program with a USBtiny ISP:

| USBtiny | Digispark |
|---------|-----------|
| MOSI | P0 |
| MISO | P1 |
| SCK | P2 |
| RESET | P5 |
| VCC | 5V |
| GND | GND |

Power the board from the USBtiny only and disconnect the optocoupler and
`OUT` while programming (P1 is also MISO).

Toolchain (Ubuntu): `sudo apt install gcc-avr avr-libc binutils-avr avrdude`.
A udev rule for the USBtiny (`1781:0c9f`, group `plugdev`) lets avrdude run without sudo.

| Command | What it does |
|---------|--------------|
| `make` | Build `power_ok.hex` |
| `make flash` | Write the firmware (erases the chip) |
| `make bod` | Write fuses: `lfuse=0xF1` (16 MHz PLL clock), `hfuse=0xDD` (brown-out detection at 2.7V) |
| `make fuses` | Read back all fuses |
| `make clean` | Remove build output |

For a new chip, run `make bod` once, then `make flash`. Expected fuses:
`lfuse=0xF1`, `hfuse=0xDD`, `efuse=0xFE`.
