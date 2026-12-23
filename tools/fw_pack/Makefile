CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c11
TARGET = fw_pack

EXTRACT = ../fw_extract/src
SRCS = src/main.c src/lz77_enc.c src/huff_enc.c src/matchfind.c \
       $(EXTRACT)/blowfish.c $(EXTRACT)/crc16.c $(EXTRACT)/huffman.c $(EXTRACT)/lz77.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $@ $(SRCS)

clean:
	rm -f $(TARGET) $(TARGET).exe

.PHONY: all clean
