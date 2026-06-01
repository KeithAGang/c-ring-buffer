#include "ring.h"
#include <stdatomic.h>
#include <stdio.h>
#include <string.h>

void rb_init(RingBuffer *self, u8 *memory, u32 capacity, u32 slot_size) {
  self->buf = memory;
  self->capacity = capacity;
  self->slot_size = slot_size;
  self->read_idx = self->write_idx = 0;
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
  if ((self->write_idx - self->read_idx) == self->capacity) {
    return false;
  }

  u32 idx = atomic_fetch_add(&self->write_idx, 1);
  memcpy(&self->buf[(idx % self->capacity) * self->slot_size], data,
         self->slot_size);
  self->write_idx += 1;
  return true;
}

bool rb_pop(RingBuffer *self, u8 *destination) {
  if (self->write_idx == self->read_idx) {
    return false;
  }
  memcpy(destination,
         &self->buf[(self->read_idx % self->capacity) * self->slot_size],
         self->slot_size);

  self->read_idx += 1;
  return true;
}
