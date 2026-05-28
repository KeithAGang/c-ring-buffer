#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef struct {
  u8 *buf;
  u32 capacity;
  u32 slot_size;
  u32 write_idx;
  u32 read_idx;

} RingBuffer;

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

  memcpy(&self->buf[(self->write_idx % self->capacity) * self->slot_size], data,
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

int main(void) {
  printf("Hello, World!\n");

  RingBuffer ring_buf;
  u8 memory[100] = {0};

  rb_init(&ring_buf, memory, 10, 2);

  rb_print(&ring_buf);

  printf("Initializing Values Into the buffer!\n");

  const u8 MAGIC_NUMBER = 42;
  u8 value[2] = {0};

  for (int i = 0; i < 11; i++) {
    value[0] = MAGIC_NUMBER + i - (i * 3);
    value[1] = value[0] + 3;
    if (!rb_push(&ring_buf, value)) {
      printf("Buffer Full!\n");
      continue;
    }
    rb_print(&ring_buf);
  }

  rb_print_buffer_contents(&ring_buf);

  printf("Popping Values from The Buffer\n");

  for (int i = 0; i < 11; i++) {
    if (!rb_pop(&ring_buf, value)) {
      printf("Buffer Empty!\n");
      break;
    }
    printf("Value Obtained: { %d, %d }\n", value[0], value[1]);
  }

  return 0;
}
