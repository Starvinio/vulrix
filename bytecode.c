#include "bytecode.h"

// initialize directly with starting capacity
static void init_block(Block *b) {
	b->length = 0; 
	b->capacity = BLOCK_START_CAPACITY;
    b->data = malloc(sizeof(uint8_t) * BLOCK_START_CAPACITY);
    return;
}

/* Function used for nearly all memory management of the buffers */
void* reallocate(void *pointer, size_t old_size, size_t new_size) {
    if (new_size == 0) {
        free(pointer);
        return NULL;
    }

    void* result = realloc(pointer, new_size);
    if (result == NULL) exit(1); // not enough memory safeguard
    return result;
}

static void append(Block *b, uint8_t byte) {
    if (b->length + 1 > b->capacity) {
        size_t old_capacity = b->capacity;
        b->capacity = GROW_CAPACITY(b->capacity);

        b->data = GROW_ARRAY(uint8_t, b->data, old_capacity, b->capacity);
    }

    b->data[b->length++] = byte;
    return;
}
