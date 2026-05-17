#ifndef MAIN_C
#define MAIN_C

#include <stdio.h>

#include "arena.h"

int main(void) {
    arena *a = arena_create_KiB(10);
    
    uint64_t *i = arena_alloc(a, sizeof(uint64_t));
    *i = 512;
    
    arena_free(a);

    return 0;
}

#endif