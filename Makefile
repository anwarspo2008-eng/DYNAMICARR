CC       = gcc
CFLAGS   = -Wall -Wextra -Iinclude

SRC      = $(wildcard src/*.c)
OBJ      = $(patsubst src/%.c, build/%.o, $(SRC))
HEADER   = include/dynarray.h

TEST_SRC = $(wildcard test/*.c)
LIB      = lib/libdynamicarr.a
TEST_BIN = bin/test

.PHONY: all test run clean

all: $(LIB)

$(LIB): $(OBJ)
	mkdir -p lib
	ar rcs $@ $^

build/%.o: src/%.c $(HEADER)
	mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

$(TEST_BIN): $(LIB) $(TEST_SRC)
	mkdir -p bin
	$(CC) $(CFLAGS) $(TEST_SRC) -Llib -ldynamicarr -o $@

test: $(TEST_BIN)

run: $(TEST_BIN)
	./$(TEST_BIN)

clean:
	rm -rf build lib bin