PROG=main
MCU=atmega328p
AVRDEV=m328p
DEV=/dev/ttyUSB0

all: $(PROG).hex

upmon: upload monitor

upload: $(PROG).hex
	avrdude -p $(AVRDEV) -c arduino -P $(DEV) -U flash:w:$(PROG).hex:i

monitor:
	arduino-cli monitor -p $(DEV)

clean:
	rm -f *.elf *.hex

%.hex: %.elf
	avr-objcopy -O ihex $< $@

%.elf: %.c
	avr-gcc -Wall -Wextra -Wpedantic -mmcu=$(MCU) -Os -o $@ $<
