#pragma once
#include <stdatomic.h>

#include "types.h"

typedef struct {
  u8 *buf;
  u32 capacity;
  u32 slot_size;
  _Atomic u32 write_idx;
  _Atomic u32 read_idx;
} RingBuffer;

typedef struct {
  u32 num_producers;
  u32 capacity;
  u32 slot_size;
  RingBuffer *bufs;
} Channel;

void ch_init(Channel *self, RingBuffer *bufs, u8 *memory, u32 num_producer,
             u32 capacity, u32 slot_size);

void rb_print(const RingBuffer *self);
void ch_print(const Channel *self);

void rb_print_buffer_contents(RingBuffer *self);

bool rb_push(RingBuffer *self, u8 *data);

bool rb_pop(RingBuffer *self, u8 *destination);

bool ch_pop(Channel *self, u8 *destination);
