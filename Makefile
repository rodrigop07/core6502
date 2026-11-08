CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I.

SRCS = CPU6502.cpp Bus.cpp main.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = m6502_emu

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f *.o $(TARGET)

.PHONY: all clean