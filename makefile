CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -Og -std=c99 -lpthread

BUILD_DIR = build
TARGET = $(BUILD_DIR)/invasion
SRC = main.c primitives.c
OBJ = $(SRC:%.c=$(BUILD_DIR)/%.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/%.o: %.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -r $(BUILD_DIR)

.phony: all clean
