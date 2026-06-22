#pragma once
#include <stdatomic.h>
#include "types.h"
#include "message.h"

#define POOL_SIZE 64
#define INVALID_HANDLE 0xFFFFFFFF

typedef struct {
    u32     next_free;   // valid only when slot is free
    Message data;        // valid only when slot is occupied
} PoolSlot;

typedef struct {
    PoolSlot slots[POOL_SIZE];
    _Atomic u32      free_head;
} Pool;

void pool_init(Pool *p);

u32 pool_alloc(Pool *p);

Message *pool_get(Pool *p, u32 handle);

void pool_free(Pool *p, u32 handle);
