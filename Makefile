CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -D_DEFAULT_SOURCE
TARGET = security

SRC = src/main.c src/lcd_i2c.c src/reed_switch.c src/buzzer.c src/camera.c src/remote.c src/doorbell.c

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) -lwiringPi -pthread

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)