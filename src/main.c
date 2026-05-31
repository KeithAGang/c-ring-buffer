#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "message.h"
#include "ring.h"
#include "types.h"

typedef struct {
  RingBuffer *rb;
  u8 sender_id;
} ProducerArgs;

void *producer(void *args) {
  ProducerArgs *prod_args = (ProducerArgs *)args;

  const u32 MAGIC_NUMBER = 42;
  Message msg = {0};

  for (int i = 0; i < 20; i++) {
    msg.instruction = i * MAGIC_NUMBER + 7 - (MAGIC_NUMBER % 19);
    msg.type = i % 3;
    msg.sender_id = prod_args->sender_id;
    if (!rb_push(prod_args->rb, (u8 *)&msg)) {
      printf("Buffer Full!\n");
      continue;
    }
    rb_print(prod_args->rb);
  }
  return NULL;
}

void *consumer(void *args) {
  ProducerArgs *prod_args = (ProducerArgs *)args;
  Message msg = {0};
  for (u32 i = 0; i < prod_args->rb->capacity; i++) {
    if (!rb_pop(prod_args->rb, (u8 *)&msg)) {
      printf("Buffer Empty!\n");
      break;
    }
    printf(
        "Value Obtained: { [%s], sender_id: uzr(%d) ==> instruction: [%d] }\n",
        message_type_str(msg.type), msg.sender_id, msg.instruction);
  }
  return NULL;
}

int main(void) {
  printf("Hello, World!\n");

  printf("sizeof Message:     %zu\n", sizeof(Message));
  printf("offset instruction: %zu\n", offsetof(Message, instruction));
  printf("offset type:        %zu\n", offsetof(Message, type));
  printf("offset sender_id:        %zu\n", offsetof(Message, sender_id));

  RingBuffer ring_buf;
  static const int CAPACITY = 10;
  u8 memory[CAPACITY * sizeof(Message)] = {0};

  rb_init(&ring_buf, memory, CAPACITY, sizeof(Message));

  rb_print(&ring_buf);

  ProducerArgs args = {.rb = &ring_buf, .sender_id = 99};
  ProducerArgs args_2 = {.rb = &ring_buf, .sender_id = 43};
  ProducerArgs args_3 = {.rb = &ring_buf, .sender_id = 0};

  pthread_t thread;
  pthread_t thread_2;
  pthread_t thread_3;
  pthread_create(&thread, NULL, producer, &args);
  pthread_create(&thread_2, NULL, producer, &args_2);
  pthread_create(&thread_3, NULL, consumer, &args_3);
  pthread_join(thread, NULL);
  pthread_join(thread_2, NULL);
  pthread_join(thread_3, NULL);

  /**
  printf("Initializing Values Into the buffer!\n");

  const u32 MAGIC_NUMBER = 42;
  Message msg = {0};
  const u8 sender_ids[] = {67, 33, 43, 88, 255};

  for (int i = 0; i < 11; i++) {
    msg.instruction = i * MAGIC_NUMBER + 7 - (MAGIC_NUMBER % 19);
    msg.type = i % 3;
    msg.sender_id = sender_ids[i % 6];
    if (!rb_push(&ring_buf, (u8 *)&msg)) {
      printf("Buffer Full!\n");
      continue;
    }
    rb_print(&ring_buf);
  }

  rb_print_buffer_contents(&ring_buf);

  printf("Popping Values from The Buffer\n");

  for (int i = 0; i < 11; i++) {
    if (!rb_pop(&ring_buf, (u8 *)&msg)) {
      printf("Buffer Empty!\n");
      break;
    }
    printf(
        "Value Obtained: { [%s], sender_id: uzr(%d) ==> instruction: [%d] }\n",
        message_type_str(msg.type), msg.sender_id, msg.instruction);
  }
  **/

  return 0;
}
