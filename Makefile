CC      = gcc
CFLAGS  = -Wall -Wextra -Iinclude
SRC     = $(wildcard src/*.c)
OBJ     = $(SRC:.c=.o)

lib/libdynamicarr.a: $(OBJ)
	mkdir -p lib
	ar rcs $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
