#include "bytecode.h"

// initialize with zero.
void chunk_init(Chunk *c) {
	c->length = 0; 
	c->capacity = 0;
    c->data = NULL;
    return;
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

void chunk_write(Chunk *c, uint8_t byte) {
    if (c->length + 1 > c->capacity) {
        size_t old_capacity = c->capacity;
        c->capacity = GROW_CAPACITY(c->capacity);

        c->data = GROW_ARRAY(uint8_t, c->data, old_capacity, c->capacity);
    }

    c->data[c->length++] = byte;
    return;
}

void chunk_free(Chunk *c) {
    FREE_ARRAY(uint8_t, c->data, c->capacity);
    chunk_init(c);
}
