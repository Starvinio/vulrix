#ifndef DEBUG_H
#define DEBUG_H

#include <stdint.h>
#include <stdio.h>

#include "bytecode.h"
#include "value.h"

void debug_chunk(Chunk *c, const char *name);

#endif
