#include "debug.h"

static size_t simple_instruction(const char *name, size_t ptr) {
    printf("%s\n", name);
    return ptr + 1;
}

static size_t const_instruction(const char *name, Chunk *chunk, size_t ptr) {
	uint8_t constant = chunk->data[ptr+1];
    printf("%-16s %4d '", name, constant);
	print_value(chunk->constants.data[constant]);
    printf("'\n");
    return ptr + 2;
}

void debug_line_array(Chunk *c) {
    for (size_t i = 0; i < c->lines.length; i++) {
        printf("[%d:%d]", c->lines.lines[i], c->lines.occurences[i]);
    }
    printf("\n");
}

static size_t debug_instruction(Chunk *c, size_t ptr) {
    uint32_t line_number = chunk_get_line_number(c, ptr);
    printf("%04zu:%d ", ptr, line_number);

    uint8_t instruction = c->data[ptr];
    switch (instruction) {
            case OP_OPEN:
              return simple_instruction("OP_OPEN", ptr); break;
            case OP_CLOSE:
              return simple_instruction("OP_CLOSE", ptr); break;
            case OP_CONST:
              return const_instruction("OP_CONST", c, ptr); break;
        default:
            printf("< Unkown Instruction %d>\n", instruction); ptr++;
        }

    return ptr;
}

void debug_chunk(Chunk *c, const char *name) {
    printf("== %s ==\n", name);

    for (size_t ptr = 0; ptr < c->length;) {
        ptr = debug_instruction(c, ptr);
    }
}
