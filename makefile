CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -Og -std=c99 -lpthread

BUILD_DIR = build
TARGET = invasion
SRC = main.c

all: $(TARGET)

$(TARGET): $(SRC)
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRC) -o $(BUILD_DIR)/$(TARGET)

clean:
	rm -r $(BUILD_DIR)

.phony: all clean
