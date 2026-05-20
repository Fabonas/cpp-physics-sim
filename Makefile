# ---------------------------------------------------------------------------
# Direct Makefile — no CMake needed
#
#   make        Build ./build/app
#   make run    Build, then run ./build/app
#   make clean  Remove build directory
#   make re     Clean + full rebuild
# ---------------------------------------------------------------------------

BUILD_DIR := build
SRC_DIR   := src

CXX      := g++
TARGET   := $(BUILD_DIR)/app

# Source files under src/
SOURCES  := $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS  := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))

# Compiler flags
CXXFLAGS := -std=c++17 -O2
CXXFLAGS += -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion
CXXFLAGS += -Wunused -Wnull-dereference -Wdouble-promotion -Wformat=2

# raylib + system libs
LDFLAGS  := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

# Include path so #include "foo.h" works from src/ files
CXXFLAGS += -I$(SRC_DIR)

# Dependency generation (rebuilds when headers change)
DEPFLAGS  = -MMD -MP
DEPS      = $(OBJECTS:.o=.d)

.PHONY: all run clean re help

.DEFAULT_GOAL := all

all: $(TARGET)

$(TARGET): $(OBJECTS) | $(BUILD_DIR)
	$(CXX) $(OBJECTS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)

re: clean all

help:
	@echo "Targets:"
	@echo "  make        Configure and build ./build/app"
	@echo "  make run    Build, then run ./build/app"
	@echo "  make clean  Remove build directory"
	@echo "  make re     Clean + full rebuild"

# Pull in auto-generated dependency files
-include $(DEPS)
