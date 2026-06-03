NAME         = $(OBJ_DIR)/main.hex
SRC          = main.c
OBJ          = $(OBJ_DIR)/main.bin
OBJ_DIR		 = ./objects
MMCU         = -mmcu=atmega328p
CONTROLLER   = m328p
F_CPU        = -DF_CPU=16000000UL
BAUD         = 115200
PROGRAMMER   = arduino
PORT         = /dev/ttyUSB0

all: hex flash

hex: $(OBJ_DIR)
	avr-gcc $(MMCU) $(F_CPU) -Os -o $(OBJ) $(SRC)
	avr-objcopy $(OBJ) $(NAME)

flash: 
	avrdude -p $(CONTROLLER) -b $(BAUD) -c $(PROGRAMMER) -P $(PORT) -D -U $(NAME)

clean:
	rm -rf $(OBJ_DIR)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

re: clean all

.PHONY: all clean re hex flash