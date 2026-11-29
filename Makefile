CC = gcc
CLFLAGS = -Wall -Wextra -Iinclude

build/vulrix: build/main.o build/builtin.o build/bytecode.o build/debug.o
	mkdir -p build
	$(CC) -o $@ $^ 

build/main.o: main.c 
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ -c $<

build/debug.o: debug.c debug.h bytecode.h
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ -c $<

build/bytecode.o: bytecode.c bytecode.h
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ -c $<

build/builtin.o: builtin.c builtin.h
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ -c $<
