#ifndef ARENA_H
#define ARENA_H

#include <stdint.h>

typedef struct arena arena;

arena* arena_create_KiB(size_t size_in_KiB);
arena* arena_create_MiB(size_t size_in_MiB);
void* arena_alloc(arena *a, size_t size);
void arena_free(arena *a);

#endif