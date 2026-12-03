#ifndef BYTECODE_H
#define BYTECODE_H

#include <stdint.h>
#include <stdlib.h>

#include "value.h"

#define BLOCK_START_CAPACITY 256

#define GROW_CAPACITY(capacity) \
  ((capacity) < 8 ? 8 : (capacity) * 2)

#define GROW_ARRAY(type, pointer, old_count, new_count) \
  (type*)reallocate((pointer), (sizeof(type) * (old_count)),    \
                    (sizeof(type) * (new_count)))

#define FREE_ARRAY(type, pointer, old_count) \
  (type*)reallocate((pointer), (sizeof(type) * (old_count)), 0) 

typedef enum {
    OP_OPEN,
  	OP_CLOSE,
  	OP_CONST,
} OpCode;

typedef struct {
    size_t length;
  	size_t capacity;
  	uint32_t *lines;
  	uint32_t *occurences;
} LineArray;


typedef struct {
    size_t length;
  	size_t capacity;
  	uint8_t *data;
	ValueArray constants;
	LineArray lines;
} Chunk;

/* Used for all dynamic memory management
 *
 * Handles following cases:
 * old_size = 0 && new_size != 0: Act like malloc()
 * old_size != 0 && new_size = 0: Act like free()
 * old_size != 0 && new_size != 0: Act like realloc()
 */
void* reallocate(void *pointer, size_t old_size, size_t new_size);

void chunk_init(Chunk *c);

void chunk_write(Chunk *chunk, uint8_t byte, uint32_t line_number);

void chunk_free(Chunk *c);

size_t chunk_add_constant(Chunk *chunk, Value value);

uint32_t chunk_get_line_number(Chunk *chunk, size_t instr_ptr);

#endif

