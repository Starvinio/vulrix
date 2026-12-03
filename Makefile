CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
MKDIR = mkdir -p build


build/vulrix: build/main.o build/builtin.o build/bytecode.o build/debug.o build/value.o
	$(MKDIR)
	$(CC) $(CFLAGS) -o $@ $^ 

build/main.o: main.c bytecode.h debug.h builtin.h
	$(MKDIR)
	$(CC) $(CFLAGS) -o $@ -c $<

build/debug.o: debug.c debug.h bytecode.h value.h
	$(MKDIR)
	$(CC) $(CFLAGS) -o $@ -c $<

build/bytecode.o: bytecode.c bytecode.h value.h
	$(MKDIR)
	$(CC) $(CFLAGS) -o $@ -c $<

build/builtin.o: builtin.c builtin.h
	$(MKDIR)
	$(CC) $(CFLAGS) -o $@ -c $<

build/value.o: value.c value.h bytecode.h
	$(MKDIR)
	$(CC) $(CFLAGS) -o $@ -c $<
