#include "arena.h"
#include <string.h>
#include <sys/mman.h>
#include <stdio.h>
#include <stdlib.h>
#define _GNU_SOURCE

Arena *ArenaAlloc(U64 size) {
    Arena *arena;
    
    size = ALIGN_POW2(size, BYTE_ALIGN);

    //arena = (Arena*) malloc(size); // TODO remove this later
    arena = (Arena*) mmap(NULL, size, PROT_READ | PROT_WRITE,
            MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (arena == MAP_FAILED) {
        fprintf(stderr, "mmap called failed\n");
       return NULL;
    }
    // TODO confirm this reservers
    arena->capacity = size;
    arena->pos = ARENA_POS+size;
    arena->err_msg = ARENA_ERR_OK;

    return arena;
}

void ArenaFree(Arena *arena) {
    if (arena == NULL) {
        fprintf(stderr, "Arena pointer given in ArenaFree is NULL\n");
        exit(1);
    }
    munmap(arena, arena->capacity);
    return;
}

void ArenaClear(Arena *arena) {
    if (arena == NULL) {
        fprintf(stderr, "Arena pointer given in ArenaClear is NULL\n");
        exit(1);
    }
    ArenaPopTo(arena, ARENA_POS);
    if (arena->err_msg == ARENA_ERR_ALLOC) {
        fprintf(stderr, "error when clearing memory in arena");
        exit(1);
    }
    arena->err_msg = ARENA_ERR_OK;
    return;
}

U64 ArenaPos(Arena *arena) {
    if (arena == NULL) {
        fprintf(stderr, "Arena pointer given in ArenaPos is NULL\n");
        return -1;
    }
    return arena->pos;
}

void* ArenaPush(Arena *arena, U64 size) {
    U64 pos_align;
    U64 new_pos;
    U8  *addr;

    if (arena == NULL) {
        fprintf(stderr, "Arena pointer given in ArenaPush is NULL\n");
        return NULL;
    }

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
    // take arenas->pos -= new_size 
    // need to check if pos - ARENA_POS is >= to that
    // if so, set arena->pos = ARENA_POS
    
    // - treating ARENA_POS like starting from 0 value point
    // and arena->pos is our offset from this
    // - size is the amount of bytes we are going to
    // push back are arena->pos since everything greater 
    // than this is non-allocated memory
    if (arena == NULL) {
        fprintf(stderr, "Arena pointer given in ArenaPop is NULL\n");
        exit(1);
    }

    if (arena->pos - ARENA_POS < size) {
        arena->pos = ARENA_POS;
        exit(1);
    } 
    arena->pos -= size;
     
    return;
}

void ArenaPopTo(Arena *arena, U64 pos) {
    // arena + pos = the position where everything past
    // that will be considered unallocated memory
    // - arena is an address and so is pos
    U64 size;

    if (arena == NULL) {
        fprintf(stderr, "Arena pointer given in ArenaPopTo is NULL\n");
        exit(1);
    }

    size = (pos < arena->pos) ? (arena->pos - pos) : 0;
    // when 0, this is due to be given a position to pop to that
    // is greater than the current buffer position of the arena
    ArenaPop(arena, size);
    return;
}

Arena *ArenaRealloc(Arena *arena, U64 size) {
    // check if we need to create a whole new arena block or if we can 
    // if we don't then we can just 
    return NULL;
}

ArenaScratch *ArenaScratchNew(Arena *arena) {
    (void) arena;
    return NULL;
}

void ArenaScratchClear(ArenaScratch *scratch) {
    (void) scratch;
    return;
}
