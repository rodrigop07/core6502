CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude

BUILD_DIR = build
HDRS = include/CPU6502.hpp include/Bus.hpp include/IBus.hpp

LIB_TARGET = $(BUILD_DIR)/libm6502.a
EMU_TARGET = $(BUILD_DIR)/m6502_emu
KLAUS_TARGET = $(BUILD_DIR)/test_klaus
INT_TARGET = $(BUILD_DIR)/test_interrupts

all: $(LIB_TARGET) $(EMU_TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: src/%.cpp $(HDRS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: examples/%.cpp $(HDRS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: tests/%.cpp $(HDRS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

lib: $(LIB_TARGET) 
$(LIB_TARGET): $(BUILD_DIR)/CPU6502.o
	ar rcs $@ $^

$(EMU_TARGET): $(BUILD_DIR)/CPU6502.o $(BUILD_DIR)/Bus.o $(BUILD_DIR)/main.o
	$(CXX) $(CXXFLAGS) -o $@ $^

klaus: $(BUILD_DIR)/CPU6502.o $(BUILD_DIR)/Bus.o $(BUILD_DIR)/test_klaus.o
	$(CXX) $(CXXFLAGS) -o $(KLAUS_TARGET) $^
	./$(KLAUS_TARGET)

test_int: $(BUILD_DIR)/CPU6502.o $(BUILD_DIR)/Bus.o $(BUILD_DIR)/test_interrupts.o
	$(CXX) $(CXXFLAGS) -o $(INT_TARGET) $^
	./$(INT_TARGET)

test: klaus test_int

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all lib klaus test_int test clean