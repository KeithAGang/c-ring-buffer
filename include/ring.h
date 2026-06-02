#pragma once
#include <bits/pthreadtypes.h>
#include <pthread.h>
#include <stdatomic.h>

#include "types.h"

typedef struct {
  u8 *buf;
  u32 capacity;
  u32 slot_size;
  u32 write_idx;
  u32 read_idx;
  _Atomic u32 seq;
  pthread_mutex_t lock;
} RingBuffer;

void rb_init(RingBuffer *self, u8 *memory, u32 capacity, u32 slot_size);

void rb_print(const RingBuffer *self);

void rb_print_buffer_contents(RingBuffer *self);

bool rb_push(RingBuffer *self, u8 *data);

bool rb_pop(RingBuffer *self, u8 *destination);
