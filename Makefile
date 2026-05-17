BUILD_DIR := build
CMAKE     := cmake

.DEFAULT_GOAL := all

.PHONY: all setup run list clean re help

help:
	@echo "Targets:"
	@echo "  make        Configure (if needed) and build ./build/app"
	@echo "  make run    Build, then run ./build/app"
	@echo "  make list   Show the built executable"
	@echo "  make clean  Remove build directory"
	@echo "  make re     Clean + full rebuild"

# Default target
all: setup
	$(CMAKE) --build $(BUILD_DIR)

setup:
	@if [ ! -f $(BUILD_DIR)/CMakeCache.txt ]; then \
		$(CMAKE) -B $(BUILD_DIR) -S .; \
	fi

list:
	@echo "Executable:"
	@ls -l $(BUILD_DIR)/app 2>/dev/null || echo "  (not built yet)"

run: all
	@echo "==> Running $(BUILD_DIR)/app"
	$(BUILD_DIR)/app

clean:
	$(RM) -r $(BUILD_DIR)

re: clean all
