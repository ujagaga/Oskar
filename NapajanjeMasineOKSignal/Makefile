MCU    = attiny85
# Digispark fuses use the 16 MHz PLL clock. Check with `make fuses` before trusting timing.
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

# lfuse 0xF1: 16 MHz PLL clock (blank chips ship at 1 MHz). hfuse 0xDD: brown-out detection at 2.7V.
bod:
	$(AVRDUDE) -U lfuse:w:0xf1:m -U hfuse:w:0xdd:m

fuses:
	$(AVRDUDE) -U lfuse:r:-:h -U hfuse:r:-:h -U efuse:r:-:h

clean:
	rm -f $(TARGET).elf $(TARGET).hex

.PHONY: all flash bod fuses clean
