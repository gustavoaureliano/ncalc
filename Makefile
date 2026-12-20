CC = gcc
SANITIZERS = -fsanitize=address,undefined
CFLAGS = -Wall -Werror -Wextra -Wpedantic -g -O0 $(SANITIZERS)

LIBS = raylib

PKG_CONFIG ?= pkg-config
DEPS_CFLAGS := $(shell $(PKG_CONFIG) --cflags $(LIBS))
DEPS_LIBS := $(shell $(PKG_CONFIG) --libs $(LIBS)) -lm

CPPFLAGS = -Iinclude -Isrc $(DEPS_CFLAGS)
LDLIBS = $(DEPS_LIBS)
LDFLAGS = $(SANITIZERS)

BUILD_DIR = build
TARGET = $(BUILD_DIR)/ncalc

SRC = \
	  src/main.c

OBJ = $(SRC:src/%.c=$(BUILD_DIR)/%.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(LDFLAGS) $^ $(LDLIBS)  -o $@

$(BUILD_DIR)/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)
