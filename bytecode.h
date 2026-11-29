#ifndef BYTECODE_H
#define BYTECODE_H

#include <stdint.h>
#include <stdlib.h>

#define BLOCK_START_CAPACITY 256

#define GROW_CAPACITY(capacity) \
  ((capacity) < 8 ? 8 : (capacity) * 2)

#define GROW_ARRAY(type, pointer, old_count, new_count) \
  (type*)reallocate(pointer, (sizeof(type) * old_count), \
             (sizeof(type) * new_count))

typedef enum {
    OPEN,
  	CLOSE,
  	NUM,
} OpCode;

typedef struct {
    size_t length;
  	size_t capacity;
  	uint8_t *data;
} Block;

void* reallocate(void *pointer, size_t old_size, size_t new_size);

#endif
