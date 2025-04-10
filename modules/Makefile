# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

# Source files and output
SRC = state.c
OBJ = $(SRC:.c=.o)
TARGET = state_test

# Default target
all: $(OBJ)

# Build the object file
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Build the test executable (if needed)
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

# Clean up build files
clean:
	rm -f $(OBJ) $(TARGET)
