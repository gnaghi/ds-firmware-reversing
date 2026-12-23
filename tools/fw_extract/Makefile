CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c11
LDFLAGS =
TARGET = fw_extract

# Work around MSYS2 TMPDIR issue on some Windows setups
SHELL := /bin/bash
export TMP := /tmp
export TEMP := /tmp
export TMPDIR := /tmp
SRCS = src/main.c src/lz77.c src/huffman.c src/blowfish.c src/crc16.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe
