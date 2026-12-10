CC      ?= cc
TARGET  := chip8
SRC     := $(wildcard src/*.c)

SDL_CFLAGS := $(shell sdl2-config --cflags)
SDL_LIBS   := $(shell sdl2-config --libs)

CFLAGS  := -std=c99 -Wall -Wextra -pedantic $(SDL_CFLAGS)
LDLIBS  := $(SDL_LIBS)

.PHONY: all release debug clean

all: release

release: CFLAGS += -O2
release: $(TARGET)

debug: CFLAGS += -g -O0 -fsanitize=address,undefined
debug: LDFLAGS += -fsanitize=address,undefined
debug: clean $(TARGET)

$(TARGET): $(SRC) $(wildcard src/*.h)
	$(CC) $(CFLAGS) $(SRC) -o $@ $(LDFLAGS) $(LDLIBS)

clean:
	rm -f $(TARGET)
