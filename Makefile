CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -fPIC
LDFLAGS = -shared
LIBM = -lm

BUILD_DIR = build
SRC_DIR = src
INCLUDE_DIR = include
TEST_C_DIR = c-tests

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
	$(CC) -I$(INCLUDE_DIR) $(TEST_C_DIR)/test_complex.c -L$(BUILD_DIR) -lcomplex -lm -o $(BUILD_DIR)/test_c
	LD_LIBRARY_PATH=$(BUILD_DIR) $(BUILD_DIR)/test_c

test-py: $(TARGET_PATH)
	LD_LIBRARY_PATH=$(BUILD_DIR) python3 python-tests/test_complex.py

syntax:
	$(CC) -fsyntax-only $(CFLAGS) -I$(INCLUDE_DIR) $(SRC_DIR)/complex.c

analyze:
	cppcheck --enable=all --suppress=missingIncludeSystem --suppress=unusedFunction -I$(INCLUDE_DIR) $(SRC_DIR)

sanitize: CFLAGS += -fsanitize=address,undefined -g -O1 -fno-omit-frame-pointer
sanitize: LDFLAGS += -fsanitize=address,undefined
sanitize: clean $(TARGET_PATH)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) $(TEST_C_DIR)/test_complex.c -L$(BUILD_DIR) -lcomplex -lm -o $(BUILD_DIR)/test_c
	LD_LIBRARY_PATH=$(BUILD_DIR) $(BUILD_DIR)/test_c

docs:
	doxygen Doxyfile
	@echo "Documentation generated in docs/html/index.html"
	@echo "Open with: xdg-open docs/html/index.html"

docs-open: docs
	xdg-open docs/html/index.html

docs-clean:
	rm -rf docs

clean: docs-clean
	rm -rf $(BUILD_DIR)

.PHONY: all test-c test-py syntax analyze sanitize docs docs-open docs-clean clean