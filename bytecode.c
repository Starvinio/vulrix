#include "bytecode.h"

// initialize with zero.
void chunk_init(Chunk *chunk) {
	chunk->length = 0; 
	chunk->capacity = 0;
    chunk->data = NULL;
	value_array_init(&chunk->constants);
}

void* reallocate(void *pointer, size_t old_size, size_t new_size) {
    if (new_size == 0) {
        free(pointer);
        return NULL;
    }

    void* result = realloc(pointer, new_size);
    if (result == NULL) exit(1); // not enough memory safeguard
    return result;
}

void chunk_write(Chunk *chunk, uint8_t byte) {
    if (chunk->length + 1 > chunk->capacity) {
        size_t old_capacity = chunk->capacity;
        chunk->capacity = GROW_CAPACITY(chunk->capacity);

        chunk->data = GROW_ARRAY(uint8_t, chunk->data, old_capacity, chunk->capacity);
    }

    chunk->data[chunk->length++] = byte;
    return;
}

void chunk_free(Chunk *chunk) {
    FREE_ARRAY(uint8_t, chunk->data, chunk->capacity);
    chunk_init(chunk);
}

size_t chunk_add_constant(Chunk *chunk, Value value) {
	value_array_write(&chunk->constants, value);
	return chunk->constants.length - 1;
}
