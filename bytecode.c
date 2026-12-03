#include "bytecode.h"

static void line_array_init(LineArray *line_array) {
	line_array->length = 0; 
	line_array->capacity = 0;
    line_array->lines = NULL;
    line_array->occurences = NULL;
}

void line_array_free(LineArray *line_array) {
    FREE_ARRAY(uint32_t, line_array->lines, line_array->capacity);
    FREE_ARRAY(uint32_t, line_array->occurences, line_array->capacity);
    line_array_init(line_array);
}

static void line_array_write(LineArray *line_array, uint32_t line) {
	if (line_array->length > 0 && line == line_array->lines[line_array->length-1]) {
		line_array->occurences[line_array->length-1]++;
		return;
	}

	if (line_array->length + 1 > line_array->capacity) {
        size_t old_capacity = line_array->capacity;
        line_array->capacity = GROW_CAPACITY(line_array->capacity);

        line_array->lines = GROW_ARRAY(uint32_t, line_array->lines, old_capacity, line_array->capacity);
        line_array->occurences = GROW_ARRAY(uint32_t, line_array->occurences, old_capacity, line_array->capacity);
    }

    line_array->lines[line_array->length] = line;
    line_array->occurences[line_array->length++] = 1;
    return;
}

// initialize with zero.
void chunk_init(Chunk *chunk) {
	chunk->length = 0; 
	chunk->capacity = 0;
    chunk->data = NULL;
	value_array_init(&chunk->constants);
	line_array_init(&chunk->lines);
}

void* reallocate(void *pointer, size_t old_size, size_t new_size) {
	(void)old_size;
    if (new_size == 0) {
        free(pointer);
        return NULL;
    }

    void* result = realloc(pointer, new_size);
    if (result == NULL) exit(1); // not enough memory safeguard
    return result;
}

void chunk_write(Chunk *chunk, uint8_t byte, uint32_t line_number) {
    if (chunk->length + 1 > chunk->capacity) {
        size_t old_capacity = chunk->capacity;
        chunk->capacity = GROW_CAPACITY(chunk->capacity);

        chunk->data = GROW_ARRAY(uint8_t, chunk->data, old_capacity, chunk->capacity);
    }

    chunk->data[chunk->length++] = byte;



	line_array_write(&chunk->lines, line_number);
    return;
}

void chunk_free(Chunk *chunk) {
    FREE_ARRAY(uint8_t, chunk->data, chunk->capacity);
	value_array_free(&chunk->constants);
	line_array_free(&chunk->lines);
    chunk_init(chunk);
}

size_t chunk_add_constant(Chunk *chunk, Value value) {
	value_array_write(&chunk->constants, value);
	return chunk->constants.length - 1;
}

uint32_t chunk_get_line_number(Chunk *chunk, size_t instr_ptr) {
    size_t line_ptr = 0;
    size_t sum_occurences = chunk->lines.occurences[line_ptr] - 1;

    while (sum_occurences < instr_ptr) {
        sum_occurences += chunk->lines.occurences[++line_ptr];
    }

    return chunk->lines.lines[line_ptr];
}
