
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -fPIC
LDFLAGS = -shared

SRC_DIR = src
INCLUDE_DIR = include
BUILD_DIR = build
LIB_DIR = lib

LIB_NAME = libsequence.so
TARGET_LIB = $(LIB_DIR)/$(LIB_NAME)

SOURCES = $(SRC_DIR)/ArraySequence.cpp $(SRC_DIR)/ListSequence.cpp

OBJECTS = $(BUILD_DIR)/ArraySequence.o $(BUILD_DIR)/ListSequence.o

INCLUDES = -I$(INCLUDE_DIR)

all: $(TARGET_LIB)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(LIB_DIR):
	mkdir -p $(LIB_DIR)

$(TARGET_LIB): $(LIB_DIR) $(BUILD_DIR) $(OBJECTS)
	$(CXX) $(LDFLAGS) -o $@ $(OBJECTS)
	@echo "Динамическая библиотека $(LIB_NAME) создана в $(LIB_DIR)"

$(BUILD_DIR)/ArraySequence.o: $(SRC_DIR)/ArraySequence.cpp $(INCLUDE_DIR)/ArraySequence.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/ListSequence.o: $(SRC_DIR)/ListSequence.cpp $(INCLUDE_DIR)/ListSequence.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(LIB_DIR)

rebuild: clean all

test: $(TARGET_LIB)
	$(CXX) -std=c++17 -I$(INCLUDE_DIR) -L$(LIB_DIR) -Wl,-rpath,$(LIB_DIR) main.cpp -o lab1 -lsequence

.PHONY: all clean rebuild test
