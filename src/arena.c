#include "arena.h"
#include <stdlib.h>
#include <string.h>

Arena *ArenaAlloc(U64 size) {
    Arena *arena;
    U8 page_size;
    
    size = (size + 7 + 8) & -8;

    arena = (Arena*) malloc(size); // remove this later
    arena->capacity = size;
    arena->pos = ARENA_POS;

    return arena;
}

void ArenaFree(Arena *arena) {
    free(arena);
    return;
}

void* ArenaPush(Arena *arena, U64 size) {
    U64 pos_align;
    U64 new_pos;
    U8  *addr;

    pos_align = ALIGN_POW2(arena->pos, BYTE_ALIGN);
    new_pos = pos_align + size;
    if (arena->capacity < new_pos) {
        return NULL; // TODO might change how this is handled later
    }

    arena->pos = new_pos;

    addr = (U8*) arena + pos_align;
    memset(addr, 0, size);
    return addr;
}

void ArenaPop(Arena *arena, U64 size) {
    memset(arena, 0, size);
    return;
}

void ArenaPopTo(Arena *arena, void *pos) {
    (void) arena;
    (void) pos;
    return;
}

ArenaScratch *ArenaScratchNew(Arena *arena) {
    (void) arena;
    return NULL;
}

void ArenaScratchClear(ArenaScratch *scratch) {
    (void) scratch;
    return;
}
