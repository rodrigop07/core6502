CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I.

HDRS = CPU6502.hpp Bus.hpp IBus.hpp
SRCS = CPU6502.cpp Bus.cpp main.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = m6502_emu
LIB_TARGET = libm6502.a

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp $(HDRS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

lib: $(LIB_TARGET)

$(LIB_TARGET): CPU6502.o
	ar rcs $@ $^

clean:
	rm -f *.o tests/*.o $(TARGET) $(LIB_TARGET) test_klaus test_interrupts

klaus: CPU6502.o Bus.o tests/test_klaus.o
	$(CXX) $(CXXFLAGS) -o test_klaus $^
	./test_klaus

test_int: CPU6502.o Bus.o tests/test_interrupts.o
	$(CXX) $(CXXFLAGS) -o test_interrupts $^
	./test_interrupts

.PHONY: all clean lib klaus test_int