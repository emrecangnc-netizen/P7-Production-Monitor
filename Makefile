CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic

all: production_monitor

production_monitor: main.c input.c input.h common.h
	$(CC) $(CFLAGS) main.c input.c -o production_monitor

clean:
	rm -f production_monitor

.PHONY: all clean
