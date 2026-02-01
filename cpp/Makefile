# Makefile for PwmApp C++ Project

# Compiler and flags
CXX := g++
CXXFLAGS := -std=c++11 -Wall -Wextra -Iinc

# Directories
SRC_DIR := src
INC_DIR := inc
OBJ_DIR := build
BIN_DIR := bin

# Source files
SOURCES := $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS := $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SOURCES))
EXECUTABLE := $(BIN_DIR)/PwmApp

# Targets
all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "Build complete: $@"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
	@echo "Cleaned build artifacts"

run: $(EXECUTABLE)
	sudo ./$(EXECUTABLE)

rebuild: clean all

.PHONY: all clean run rebuild

# Help target
help:
	@echo "Available targets:"
	@echo "  all     - Build the project (default)"
	@echo "  clean   - Remove build artifacts"
	@echo "  run     - Build and run the executable"
	@echo "  rebuild - Clean and rebuild"