/*
 * @file arena.h
 * @author James Ogle
 * @brief Provides basic libray API for arena-style memory
 * allocation
 *
 * Outside resources I found helpful:
 * - https://youtu.be/jgiMagdjA1s?si=Ni9-XXGFlnIJEmqR
 *   -> MagicalBat malloc video
 * - https://www.dgtlgrove.com/p/untangling-lifetimes-the-arena-allocator
 **/

#ifndef ARENA_H
#define ARENA_H

#include <sys/mman.h>
#include <stdint.h>
#include <unistd.h>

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
#define PAGE_SIZE sysconf(_SC_PAGESIZE)
// p -> BYTE_ALIGN
// aligns number up to power of 2
#define ALIGN_POW2(num, pow) \
    ((U64)num + ((U64)pow - 1) + (U64)pow) & (- (U64)pow) 

// helpful defines when using this library
#define PUSH_STRUCT(arena, type) \
    Arena* ArenaPush(arena, sizeof(type))
#define PUSH_ARRAY(arena, type, n) \
    Arena* ArenaPush(arena, sizeof(type) * n)

typedef enum {
    ARENA_ERR_ALLOC,
    ARENA_ERR_OK
} ArenaErrMsg;

typedef struct arena {
    U64 pos;
    U64 capacity;  // typically set this to page size of system
    ArenaErrMsg err_msg;
} Arena;

typedef struct arena_scratch {
    Arena *arena;
    U64 size;
} ArenaScratch;

/**
 * @name ArenaAlloc
 * @brief starts allocation for a new arena and returns 
 * address of that arena. Note this should be called before
 * PUSH.
 * @parameter size The amount of memory you want to be 
 * reserved for the Arena
 **/
Arena *ArenaAlloc(U64 size);

/**
 * @name ArenaFree
 * @brief gives all memory in arena back to the OS
 * @parameter arena the arena object you want to free
 **/
void ArenaFree(Arena *arena);

/**
 * @name ArenaClear
 * @brief clears all memory in the arena. Does not return
 * memory to the operating system.
 * @parameter arena the arena object you want to clear
 **/
void ArenaClear(Arena *arena);

/**
 * @name ArenaPos
 * @brief returns the current position in the arena to the
 * caller
 * @paramter arena the arena you want the current position of
 * @ret The current position in the arena
 **/
U64 ArenaPos(Arena *arena);

/**
 * @name ArenaPush
 * @brief Requests alloacated memory from the specified arena
 * @parameter arena the arena object you want to push allocated
 * data onto
 * @parameter size amount of memory being allocated
 * @ret starting location of newly pushed memory
 **/
void* ArenaPush(Arena *arena, U64 size);

/**
 * @name ArenaPop
 * @brief Clears the given memory amount based off size
 * @parameter arena The arena object
 * @parameter size The amount of memory being allocated away from
 * the user (aka being given back to the arena)
 **/
void ArenaPop(Arena *arena, U64 size);

/**
 * @name ArenaPopTo
 * @brief Clears memory in the arena after the given position
 * @parameter arena The arena object
 * @parameter pos The buffer position in the arena that is the starting point
 * where everything after is being cleaning (aka Popped off)
 **/
void ArenaPopTo(Arena *arena, U64 pos);

/**
 * @name ArenaRealloc
 * @brief reallocates the inputted arena into a new memory space. (Similar to how
 * the std library realloc works in conjuction with malloc). Useful for handling
 * dynamic lists inside an arena.
 * @parameter arena arena that is being reallocated
 * @parameter size specified ammount of the reallocation of memory 
 * @ret new location 
 **/
Arena *ArenaRealloc(Arena *arena, U64 size);

/**
 * @name ArenaScratch
 * @brief takes an already created arena and creates a scratch space
 * within that arena. Should be used temperorarily such as only within
 * small functions/procedures, and should be cleared once that procedure
 * finishees.
 * @parameter arena The main arena that will be holding the scratch
 * arena
 **/
ArenaScratch *ArenaScratchNew(Arena *arena);

/**
 * @name ArenaScratchClear
 * @brief 
 * @parameter scratch The ArenaScratch object that needs to be cleared and
 * removed after its use is compeleted
 **/
void ArenaScratchClear(ArenaScratch *scratch);
#endif

