CC = gcc
CFLAGS = -Wall -ansi -pedantic -g
TARGET = assembler

OBJS = main.o preassembler.o firstpass.o secondpass.o instructions.o mcrohelpers.o symboltable.o utils.o errors.o filecreator.o bitwise_ops.o directives.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c globals.h mcrohelpers.h symboltable.h errors.h preassembler.h firstpass.h secondpass.h utils.h filecreator.h
	$(CC) $(CFLAGS) -c main.c

preassembler.o: preassembler.c preassembler.h globals.h errors.h utils.h mcrohelpers.h
	$(CC) $(CFLAGS) -c preassembler.c

firstpass.o: firstpass.c firstpass.h globals.h instructions.h utils.h errors.h symboltable.h mcrohelpers.h directives.h
	$(CC) $(CFLAGS) -c firstpass.c

secondpass.o: secondpass.c secondpass.h globals.h symboltable.h instructions.h errors.h utils.h bitwise_ops.h
	$(CC) $(CFLAGS) -c secondpass.c

instructions.o: instructions.c instructions.h globals.h errors.h utils.h symboltable.h mcrohelpers.h bitwise_ops.h
	$(CC) $(CFLAGS) -c instructions.c

mcrohelpers.o: mcrohelpers.c mcrohelpers.h globals.h errors.h utils.h
	$(CC) $(CFLAGS) -c mcrohelpers.c

symboltable.o: symboltable.c symboltable.h utils.h globals.h mcrohelpers.h errors.h
	$(CC) $(CFLAGS) -c symboltable.c

filecreator.o: filecreator.c filecreator.h utils.h globals.h errors.h symboltable.h
	$(CC) $(CFLAGS) -c filecreator.c

utils.o: utils.c utils.h errors.h globals.h instructions.h directives.h
	$(CC) $(CFLAGS) -c utils.c

errors.o: errors.c errors.h
	$(CC) $(CFLAGS) -c errors.c

bitwise_ops.o: bitwise_ops.c bitwise_ops.h globals.h utils.h errors.h instructions.h globals.h
	$(CC) $(CFLAGS) -c bitwise_ops.c

directives.o: directives.c directives.h symboltable.h errors.h mcrohelpers.h utils.h bitwise_ops.h globals.h
	$(CC) $(CFLAGS) -c directives.c

clean:
	rm -f *.o $(TARGET)
