#ifndef ARENA_C
#define ARENA_C

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "arena.h"

#define WORD_SIZE (sizeof(void *))

typedef struct arena {
    size_t capacity;
    size_t previous_offset; 
    size_t current_offset;
    uint8_t base[];
} arena;

static size_t KiB_to_bytes(size_t size_in_KiB) {
    return (size_in_KiB << 10);
}

static size_t MiB_to_bytes(size_t size_in_MiB) {
    return (size_in_MiB << 20);
}

static bool is_power_of_two(uintptr_t x) {
    return (x & (x - 1)) == 0;
}

static inline uint64_t align_up_pow2(uint64_t n, uint64_t p) {
    return (n + (p - 1)) & ~(p - 1);
}

arena* arena_create_KiB(size_t size_in_KiB) {
    size_t size_in_bytes = KiB_to_bytes(size_in_KiB);
    arena* a = malloc(sizeof(arena) + size_in_bytes);

    if (a == NULL) {
        return NULL;
    }

    a->capacity = size_in_bytes;
    a->current_offset = 0;
    a->previous_offset = 0;
    return a;
}

arena* arena_create_MiB(size_t size_in_MiB) {
    size_t size_in_bytes = MiB_to_bytes(size_in_MiB);
    arena* a = malloc(sizeof(arena) + size_in_bytes);

    if (a == NULL) {
        return NULL;
    }

    a->capacity = size_in_bytes;
    a->current_offset = 0;
    a->previous_offset = 0;
    return a;
}

void* arena_alloc(arena *a, size_t size) { 
    size_t alligned_offset = align_up_pow2(a->current_offset, WORD_SIZE); 

    if (alligned_offset + size > a->capacity) {
       return NULL; 
    }
    
    void *ptr = &a->base[a->current_offset];
    a->previous_offset = a->current_offset;
    a->current_offset = alligned_offset + size;

    memset(ptr, 0, size);
    return ptr;
}

void arena_free(arena *a) {
    free(a);
}


#endif