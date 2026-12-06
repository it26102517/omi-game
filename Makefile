CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude

TARGET = omi-game

SRC = src/main.c src/card.c src/game.c

all: $(TARGET)

$(TARGET): $(SRC) include/card.h include/game.h
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean

