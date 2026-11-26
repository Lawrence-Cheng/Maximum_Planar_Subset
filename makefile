# === Compiler settings ===
CXX := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wshadow -Wconversion

# === Directories ===
SRC := src
BIN := bin
TARGET := $(BIN)/mps

# === Source files ===
SRCS := $(SRC)/main.cpp $(SRC)/mps.cpp
OBJS := $(SRCS:.cpp=.o)

# === Default rule ===
all: $(TARGET)

$(TARGET): $(OBJS) | $(BIN)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

$(SRC)/%.o: $(SRC)/%.cpp $(SRC)/mps.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BIN):
	mkdir -p $(BIN)

clean:
	rm -f $(SRC)/*.o $(TARGET)
