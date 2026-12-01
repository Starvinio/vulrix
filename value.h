#ifndef VALUE_H
#define VALUE_H

#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

typedef double Value;

typedef struct {
	size_t length;
	size_t capacity;
	Value *data;
} ValueArray;


#include "bytecode.h"

void value_array_init(ValueArray *array);

void value_array_write(ValueArray *array, Value value);

void value_array_free(ValueArray *array);

void print_value(Value Value);

#endif
