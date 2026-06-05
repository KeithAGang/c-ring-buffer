#include "ring.h"
#include <stdatomic.h>
#include <stdio.h>
#include <string.h>

void ch_init(Channel *self, RingBuffer *bufs, u8 *memory, u32 num_producers,
             u32 capacity, u32 slot_size) {
  self->slot_size = slot_size;
  self->capacity = capacity;
  self->num_producers = num_producers;
  self->bufs = bufs;

  for (u32 i = 0; i < num_producers; i++) {
    self->bufs[i].buf = memory + (i * capacity * slot_size);
    self->bufs[i].capacity = capacity;
    self->bufs[i].slot_size = slot_size;
    self->bufs[i].write_idx = 0;
    self->bufs[i].read_idx = 0;
  }
}

void rb_print(const RingBuffer *self) {
  printf("==========================\n");
  printf("Ring Buffer State:\n");
  printf("Buffer: %p\n", (void *)self->buf);

  printf("Capacity: %u\n", self->capacity);
  printf("Slot Size: %u\n", self->slot_size);
  printf("Read Index: %u\n", self->read_idx);
  printf("Write Index: %u\n", self->write_idx);

  printf("==========================\n");
}

void ch_print(const Channel *self) {
  printf("==========================\n");
  printf("Channel State:\n");
  printf("Producers: %u\n", self->num_producers);
  printf("Capacity:  %u\n", self->capacity);
  printf("Slot Size: %u\n", self->slot_size);
  for (u32 i = 0; i < self->num_producers; i++) {
    printf("  Ring %u: write=%u read=%u\n", i, self->bufs[i].write_idx,
           self->bufs[i].read_idx);
  }
  printf("==========================\n");
}

void rb_print_buffer_contents(RingBuffer *self) {

  printf("Slots: ");

  for (u32 i = 0; i < self->write_idx; i++) {
    printf("[");
    for (u32 j = 0; j < self->slot_size; j++) {
      printf(" %02X ", self->buf[(i % self->capacity) * self->slot_size + j]);
    }
    printf("] ");
  }

  printf("\n");
}

bool rb_push(RingBuffer *self, u8 *data) {

  // Lock the buffer

  if ((self->write_idx - self->read_idx) == self->capacity) {
    return false;
  }

  memcpy(&self->buf[(self->write_idx % self->capacity) * self->slot_size], data,
         self->slot_size);
  // calculate new index first
  u32 new_idx = (self->write_idx + 1);

  // then store it atomically with release ordering
  atomic_store_explicit(&self->write_idx, new_idx, memory_order_release);
  return true;
}

bool rb_pop(RingBuffer *self, u8 *destination) {
  while (true) {

    // step 1 acquire — guarantees we see all data written before producer's
    // release
    u32 w = atomic_load_explicit(&self->write_idx, memory_order_acquire);
    if (w == atomic_load_explicit(&self->read_idx, memory_order_relaxed)) {
      return false;
    }

    // step 2: check empty
    if (self->write_idx == self->read_idx) {
      return false;
    }

    // step 3: read data into destination
    memcpy(destination,
           &self->buf[(self->read_idx % self->capacity) * self->slot_size],
           self->slot_size);

    u32 new_read_idx = self->read_idx + 1;
    atomic_store_explicit(&self->read_idx, new_read_idx, memory_order_release);
    return true;

    // seq changed — retry from step 1, read_idx unchanged
  }
}

bool ch_pop(Channel *self, u8 *destination) {
  for (u32 i = 0; i < self->num_producers; i++) {
    if (rb_pop(&self->bufs[i], destination)) {
      return true;
    }
  }
  return false;
}
