CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -fPIC
LDFLAGS = -shared
LIBM = -lm

BUILD_DIR = build
SRC_DIR = src
INCLUDE_DIR = include

TARGET = libcomplex.so
TARGET_PATH = $(BUILD_DIR)/$(TARGET)

OBJ = $(BUILD_DIR)/complex.o

all: $(TARGET_PATH)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(OBJ): $(SRC_DIR)/complex.c $(INCLUDE_DIR)/complex.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

$(TARGET_PATH): $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^ $(LIBM)

test-c: $(TARGET_PATH)
	$(CC) -I$(INCLUDE_DIR) c-tests/test_complex.c -L$(BUILD_DIR) -lcomplex -lm -o $(BUILD_DIR)/test_c
	LD_LIBRARY_PATH=$(BUILD_DIR) $(BUILD_DIR)/test_c

test-py: $(TARGET_PATH)
	LD_LIBRARY_PATH=$(BUILD_DIR) python3 python-tests/test_complex.py

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all test-c test-py clean