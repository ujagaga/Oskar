MCU    = attiny85
# Digispark fuses use the 16 MHz PLL clock.
F_CPU  = 16000000UL
TARGET = power_ok

AVRDUDE = avrdude -c usbtiny -p t85

all: $(TARGET).hex

$(TARGET).elf: $(TARGET).c
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -o $@ $<

$(TARGET).hex: $(TARGET).elf
	avr-objcopy -O ihex -R .eeprom $< $@
	avr-size --mcu=$(MCU) $<

flash: $(TARGET).hex
	$(AVRDUDE) -U flash:w:$<:i

clean:
	rm -f $(TARGET).elf $(TARGET).hex

.PHONY: all flash clean
