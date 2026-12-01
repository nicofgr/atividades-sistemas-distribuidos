CC      := mpicc
CFLAGS  := -Wall -Wextra -std=c99 -g -Iinclude 
LDFLAGS := -lm -lgmp

TARGET  := saida.out
SRC_DIR := src
INC_DIR := include
OBJ_DIR := build

SRCS    := $(wildcard $(SRC_DIR)/*.c)
OBJS    := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))
DEPS    := $(OBJS:.o=.d)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

run: $(TARGET)
	mpiexec --use-hwthread-cpus -n 1 ./$(TARGET) 
	mpiexec --use-hwthread-cpus -n 2 ./$(TARGET)
	mpiexec --use-hwthread-cpus -n 4 ./$(TARGET)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

-include $(DEPS)
