CC      := gcc
CFLAGS  := -std=c11 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS:= -Iinclude

BUILD   := build
BIN     := bin

LIB_OBJ := $(BUILD)/dynamic_array.o
DEMO_OBJ:= $(BUILD)/main.o

.PHONY: all clean run

all: $(BIN)/demo

$(BIN)/demo: $(LIB_OBJ) $(DEMO_OBJ) | $(BIN)
	$(CC) $^ -o $@

$(BUILD)/%.o: src/%.c | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BIN) $(BUILD):
	mkdir -p $@

run: all
	./$(BIN)/demo

clean:
	rm -rf $(BUILD) $(BIN)
