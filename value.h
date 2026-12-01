#ifndef VALUE_H
#define VALUE_H

#include <stdint.h>
#include <stdlib.h>

typedef double Value;

typedef struct {
	size_t length;
	size_t capacity;
	Value *data;
} ValueArray;


void value_array_init(ValueArray *array);

void value_array_write(ValueArray *array, Value value);

void value_array_free(ValueArray *array);

#endif
