CC      = gcc
CFLAGS  = -Wall -Wextra -Iinclude

BIN_DIR = bin
TARGET  = $(BIN_DIR)/app.exe

SRCS    = $(wildcard src/*.c)
HEADER  = include/dynarray.h

.PHONY: all run clean rebuild

all: $(TARGET)

$(TARGET): $(SRCS) $(HEADER)
	@if not exist $(BIN_DIR) mkdir $(BIN_DIR)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET)
	.\$(BIN_DIR)\app.exe

clean:
	@if exist $(BIN_DIR) rmdir /S /Q $(BIN_DIR)

rebuild: clean all