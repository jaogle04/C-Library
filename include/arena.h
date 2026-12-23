/*
 * @file arena.h
 * @author James Ogle
 * @brief Provides basic libray API for arena-style memory
 * allocation
 **/

#pragma once
#include <sys/mman.h>
#include <stdint.h>

#ifndef ARENA_H
#define ARENA_H

typedef int8_t I8; 
typedef int16_t I16;
typedef int32_t I32;
typedef int64_t I64;
typedef uint8_t U8; 
typedef uint16_t U16;
typedef uint32_t U32;
typedef uint64_t U64;

#define ARENA_POS (sizeof(Arena))
#define BYTE_ALIGN (sizeof(void*))
// p -> BYTE_ALIGN
// aligns number up to power of 2
#define ALIGN_POW2(num, pow) \
    ((U64)num + ((U64)pow - 1) + (U64)pow) & (- (U64)pow) 

typedef struct arena {
    U64 pos;
    U64 capacity;  // typically set this to page size of system
} Arena;

typedef struct arena_scratch {
    Arena *arena;
    U64 size;
} ArenaScratch;

/**
 * @name
 * @brief starts allocation for a new aren and returns 
 * address of that arena
 **/
Arena *ArenaAlloc(U64 size);

/**
 * @name
 * @brief gives all memory in arena back to the OS
 **/
void ArenaFree(Arena *arena);

/**
 * @name ArenaClear
 * @brief clears all memory in the arena
 **/
void ArenaClear(Arena *arena);

/**
 * @name ArenaPush
 * @brief
 * @parameter arena
 * @parameter size
 * @ret starting location of newly pushed memory
 **/
void* ArenaPush(Arena *arena, U64 size);

/**
 * @name
 * @brief Clears the given memory amount based off size
 * @parameter
 * @parameter
 **/
void ArenaPop(Arena *arena, U64 size);

/**
 * @name
 * @brief Clears memory in the arena after the given ptr
 **/
void ArenaPopTo(Arena *arena, void* pos);

/**
 * @name ArenaScratch
 * @brief takes an already created arena and takes the 
 * given position
 **/
ArenaScratch *ArenaScratchNew(Arena *arena);

/**
 * @name
 * @brief 
 **/
void ArenaScratchClear(ArenaScratch *scratch);
#endif

