CC := cc
CFLAGS := -std=c11 -Wall -Wextra -O2 -Iinclude
LDLIBS := -lm

SRC := src/renderer.c
DEMO_SRC := examples/demo.c
BIN_DIR := bin
BIN := $(BIN_DIR)/demo

.PHONY: all run clean

all: $(BIN)

$(BIN): $(SRC) $(DEMO_SRC) | $(BIN_DIR)
	$(CC) $(CFLAGS) $(SRC) $(DEMO_SRC) -o $(BIN) $(LDLIBS)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

run: $(BIN)
	./$(BIN)

clean:
	rm -rf $(BIN_DIR) test_shapes.ppm
