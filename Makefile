CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic

BUILD_DIR := build
TARGET := $(BUILD_DIR)/cook-to-perfection.exe
SOURCE := main.cpp

ifeq ($(OS),Windows_NT)
CREATE_BUILD_DIR = cmd.exe /C if not exist $(subst /,\,$(BUILD_DIR)) mkdir $(subst /,\,$(BUILD_DIR))
else
CREATE_BUILD_DIR = mkdir -p $(BUILD_DIR)
endif

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CREATE_BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SOURCE) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

ifeq ($(OS),Windows_NT)
clean:
	cmd.exe /C if exist $(subst /,\,$(TARGET)) del /Q $(subst /,\,$(TARGET))
else
clean:
	rm -f $(TARGET)
endif
