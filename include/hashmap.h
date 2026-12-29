/**
 * @file hashmap.h
 * @author James Ogle
 * @brief hash map API library meant to mimick how
 * unordered map will work in C++ library.
 **/

#ifndef HASHMAP_H
#define HASHMAP_H

#include "value.h"


typedef enum hashmap_err_msg {
    HM_HASH_ERROR,
    HM_ALLOC_ERROR,
    HM_ADD_ERROR,
    HM_DELETE_ERROR,
    HM_OK
} HmErrMsg;

typedef struct {
    Value key;
    Value val;
} HmNode;

typedef struct {
    int capacity;
    HmErrMsg err_msg;
    // TODO store list data here
} HashMap;

// TODO write hash function only as a helper inside implementation file

extern HashMap *HmAlloc(unsigned long size);
extern HashMap *HmRealloc(HashMap *map);
extern int HmDestroy(HashMap *map);

// TODO need to do this for all Hm types, current
// example is just for ints
extern int HmInsertInt(Value key, Value val);
extern int HmRemoveInt(Value key);
extern HmNode HmFindInt(Value key);



#endif
