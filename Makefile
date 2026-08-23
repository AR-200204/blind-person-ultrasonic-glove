# Project Settings
TARGET = main
MCU = atmega328p
F_CPU = 16000000UL
PORT = usb
PROGRAMMER = usbasp
BITCLOCK = 1024

# Compiler & Tools
CC = avr-gcc
OBJCOPY = avr-objcopy
AVRDUDE = avrdude

# Flags
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall

# Default target
all: $(TARGET).hex

$(TARGET).elf: $(TARGET).c
	@echo "Compiling..."
	@$(CC) $(CFLAGS) -o $(TARGET).elf $(TARGET).c

$(TARGET).hex: $(TARGET).elf
	@echo "Generating HEX..."
	@$(OBJCOPY) -O ihex $(TARGET).elf $(TARGET).hex

# Flash target
run: $(TARGET).hex
	@echo "Flashing to ATmega328P..."
	@sudo $(AVRDUDE) -c $(PROGRAMMER) -p $(MCU) -P $(PORT) -B $(BITCLOCK) -F -V -U flash:w:$(TARGET).hex
	@echo "Done."

# Set fuses for external 16MHz crystal
fuse:
	@echo "Setting fuses for 16MHz external crystal..."
	@sudo $(AVRDUDE) -c $(PROGRAMMER) -p $(MCU) -P $(PORT) -B $(BITCLOCK) -F -U lfuse:w:0xFF:m

# Read chip signature (quick alive-check)
signature:
	@sudo $(AVRDUDE) -c $(PROGRAMMER) -p $(MCU) -P $(PORT) -B $(BITCLOCK) -F -U signature:r:-:h

# Clean
clean:
	@echo "Cleaning..."
	@rm -f $(TARGET).elf $(TARGET).hex
