#ifndef DEBUG_H
#define DEBUG_H

#include <stdint.h>
#include <stdio.h>

#include "bytecode.h"

void debug_chunk(Chunk *c, const char *name);

#endif
