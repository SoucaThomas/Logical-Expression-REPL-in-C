# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -g
LDFLAGS =

# Directories
SRC_DIR = src
BUILD_DIR = build
LEXER_DIR = $(SRC_DIR)/lexer
PARSER_DIR = $(SRC_DIR)/parser

# Source files
SRCS = $(SRC_DIR)/main.c $(LEXER_DIR)/lexer.c $(PARSER_DIR)/parser.c

# Object files (in build directory)
OBJS = $(BUILD_DIR)/main.o $(BUILD_DIR)/lexer.o $(BUILD_DIR)/parser.o

# Output executable
TARGET = $(BUILD_DIR)/program

# Default target
all: $(TARGET)

# Create build directory if it doesn't exist
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Build the executable
$(TARGET): $(BUILD_DIR) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Compile lexer.c
$(BUILD_DIR)/lexer.o: $(LEXER_DIR)/lexer.c
	$(CC) $(CFLAGS) -c $(LEXER_DIR)/lexer.c -o $(BUILD_DIR)/lexer.o

# Compile parser.c
$(BUILD_DIR)/parser.o: $(PARSER_DIR)/parser.c
	$(CC) $(CFLAGS) -c $(PARSER_DIR)/parser.c -o $(BUILD_DIR)/parser.o

# Compile main.c
$(BUILD_DIR)/main.o: $(SRC_DIR)/main.c
	$(CC) $(CFLAGS) -c $(SRC_DIR)/main.c -o $(BUILD_DIR)/main.o

# Run the program
run: $(TARGET)
	./$(TARGET)

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR)

# Phony targets
.PHONY: all run clean
