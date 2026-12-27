CC      = gcc
CFLAGS  = -Wall -ansi -pedantic -g -I$(INC_DIR)
TARGET  = assembler

SRC_DIR = src
INC_DIR = include
OBJ_DIR = build

OBJS = \
	$(OBJ_DIR)/main.o \
	$(OBJ_DIR)/preassembler.o \
	$(OBJ_DIR)/firstpass.o \
	$(OBJ_DIR)/secondpass.o \
	$(OBJ_DIR)/instructions.o \
	$(OBJ_DIR)/mcrohelpers.o \
	$(OBJ_DIR)/symboltable.o \
	$(OBJ_DIR)/utils.o \
	$(OBJ_DIR)/errors.o \
	$(OBJ_DIR)/filecreator.o \
	$(OBJ_DIR)/bitwise_ops.o \
	$(OBJ_DIR)/directives.o

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/main.o: $(INC_DIR)/globals.h $(INC_DIR)/mcrohelpers.h $(INC_DIR)/symboltable.h $(INC_DIR)/errors.h $(INC_DIR)/preassembler.h $(INC_DIR)/firstpass.h $(INC_DIR)/secondpass.h $(INC_DIR)/utils.h $(INC_DIR)/filecreator.h
$(OBJ_DIR)/preassembler.o: $(INC_DIR)/preassembler.h $(INC_DIR)/globals.h $(INC_DIR)/errors.h $(INC_DIR)/utils.h $(INC_DIR)/mcrohelpers.h
$(OBJ_DIR)/firstpass.o: $(INC_DIR)/firstpass.h $(INC_DIR)/globals.h $(INC_DIR)/instructions.h $(INC_DIR)/utils.h $(INC_DIR)/errors.h $(INC_DIR)/symboltable.h $(INC_DIR)/mcrohelpers.h $(INC_DIR)/directives.h
$(OBJ_DIR)/secondpass.o: $(INC_DIR)/secondpass.h $(INC_DIR)/globals.h $(INC_DIR)/symboltable.h $(INC_DIR)/instructions.h $(INC_DIR)/errors.h $(INC_DIR)/utils.h $(INC_DIR)/bitwise_ops.h
$(OBJ_DIR)/instructions.o: $(INC_DIR)/instructions.h $(INC_DIR)/globals.h $(INC_DIR)/errors.h $(INC_DIR)/utils.h $(INC_DIR)/symboltable.h $(INC_DIR)/mcrohelpers.h $(INC_DIR)/bitwise_ops.h
$(OBJ_DIR)/mcrohelpers.o: $(INC_DIR)/mcrohelpers.h $(INC_DIR)/globals.h $(INC_DIR)/errors.h $(INC_DIR)/utils.h
$(OBJ_DIR)/symboltable.o: $(INC_DIR)/symboltable.h $(INC_DIR)/utils.h $(INC_DIR)/globals.h $(INC_DIR)/mcrohelpers.h $(INC_DIR)/errors.h
$(OBJ_DIR)/filecreator.o: $(INC_DIR)/filecreator.h $(INC_DIR)/utils.h $(INC_DIR)/globals.h $(INC_DIR)/errors.h $(INC_DIR)/symboltable.h
$(OBJ_DIR)/utils.o: $(INC_DIR)/utils.h $(INC_DIR)/errors.h $(INC_DIR)/globals.h $(INC_DIR)/instructions.h $(INC_DIR)/directives.h
$(OBJ_DIR)/errors.o: $(INC_DIR)/errors.h
$(OBJ_DIR)/bitwise_ops.o: $(INC_DIR)/bitwise_ops.h $(INC_DIR)/globals.h $(INC_DIR)/utils.h $(INC_DIR)/errors.h $(INC_DIR)/instructions.h
$(OBJ_DIR)/directives.o: $(INC_DIR)/directives.h $(INC_DIR)/symboltable.h $(INC_DIR)/errors.h $(INC_DIR)/mcrohelpers.h $(INC_DIR)/utils.h $(INC_DIR)/bitwise_ops.h $(INC_DIR)/globals.h

clean:
	rm -rf $(OBJ_DIR) $(TARGET)
