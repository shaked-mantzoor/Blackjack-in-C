CC = gcc
CFLAGS = -Iinclude -Wall -Wextra -std=c11
SRC = $(wildcard src/*.c)
TARGET = blackjack

AUTHOR = Shaked Mantzoor

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	$(RM) $(TARGET)

about:
	@echo "Author: $(AUTHOR)"