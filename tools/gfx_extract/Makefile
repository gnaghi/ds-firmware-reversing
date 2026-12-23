CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c11
LDFLAGS =
TARGET = gfx_extract
SRCS = src/main.c src/tiles.c src/palette.c src/png_export.c
OBJS = $(SRCS:.c=.o)

# Detect libpng availability
HAS_LIBPNG := $(shell pkg-config --exists libpng 2>/dev/null && echo 1 || echo 0)

ifeq ($(HAS_LIBPNG),1)
  CFLAGS += -DHAS_LIBPNG $(shell pkg-config --cflags libpng)
  LDFLAGS += $(shell pkg-config --libs libpng)
else
  # Try direct linking (common on MSYS2/MinGW)
  CFLAGS += -DHAS_LIBPNG
  LDFLAGS += -lpng -lz
endif

# Use NO_PNG=1 to build without libpng support
ifdef NO_PNG
  CFLAGS := $(filter-out -DHAS_LIBPNG,$(CFLAGS))
  LDFLAGS := $(filter-out -lpng -lz,$(LDFLAGS))
  LDFLAGS := $(filter-out $(shell pkg-config --libs libpng 2>/dev/null),$(LDFLAGS))
endif

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe

.PHONY: all clean
