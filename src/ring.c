#include "ring.h"
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <string.h>

void rb_init(RingBuffer *self, u8 *memory, u32 capacity, u32 slot_size) {
  self->buf = memory;
  self->capacity = capacity;
  self->slot_size = slot_size;
  self->read_idx = self->write_idx = 0;
  self->seq = 0;
  pthread_mutex_init(&self->lock, NULL);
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

  // Lock the buffer
  pthread_mutex_lock(&self->lock);

  if ((self->write_idx - self->read_idx) == self->capacity) {
    pthread_mutex_unlock(&self->lock);
    return false;
  }

  atomic_store_explicit(&self->seq, self->seq + 1, memory_order_relaxed);
  memcpy(&self->buf[(self->write_idx % self->capacity) * self->slot_size], data,
         self->slot_size);
  self->write_idx += 1;
  atomic_thread_fence(memory_order_release);
  atomic_store_explicit(&self->seq, self->seq + 1, memory_order_release);

  pthread_mutex_unlock(&self->lock);

  return true;
}

bool rb_pop(RingBuffer *self, u8 *destination) {
  while (true) {
    // step 1: wait for even seq
    u32 seq_before;
    do {
      seq_before = atomic_load(&self->seq);
    } while (seq_before & 1);

    // step 2: check empty
    if (self->write_idx == self->read_idx) {
      return false;
    }

    // step 3: read data into destination
    memcpy(destination,
           &self->buf[(self->read_idx % self->capacity) * self->slot_size],
           self->slot_size);

    // step 4: verify seq unchanged
    u32 seq_after = atomic_load(&self->seq);
    if (seq_after == seq_before) {
      self->read_idx += 1; // only advance if read was clean
      return true;
    }
    // seq changed — retry from step 1, read_idx unchanged
  }
}
