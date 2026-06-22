#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "message.h"
#include "pool.h"
#include "ring.h"
#include "types.h"

typedef struct {
  RingBuffer *rb;
  Pool *pool;
  u8 sender_id;
} ProducerArgs;

typedef struct {
  Channel *ch;
  Pool *pool;
} ConsumerArgs;

void *producer(void *args) {
  ProducerArgs *prod_args = (ProducerArgs *)args;

  const u32 MAGIC_NUMBER = 42;

  for (int i = 0; i < 20; i++) {
    // get a slot from the pool
    u32 h = pool_alloc(prod_args->pool);
    while (h == INVALID_HANDLE) {
      h = pool_alloc(prod_args->pool); // pool full, retry
    }

    Message *slot = pool_get(prod_args->pool, h);

    // push the handle (4 bytes), not the message
   
      slot->instruction = i * MAGIC_NUMBER + 7 - (MAGIC_NUMBER % 19);
      slot->type = i % 3;
      slot->sender_id = prod_args->sender_id;
      while (!rb_push(prod_args->rb, (u8 *)&h)) {
      }
    
  }
  return NULL;
}

void *consumer(void *args) {
  ConsumerArgs *cons_args = (ConsumerArgs *)args;

  for (u32 i = 0; i < 40; i++) {
    // pop the handle (4 bytes)
    u32 h;
    while (!ch_pop(cons_args->ch, (u8 *)&h)) {
    }

    // read directly from the pool slot
    Message *slot = pool_get(cons_args->pool, h);
    printf("{ [%s] sender:%d instr:%d }\n", message_type_str(slot->type),
           slot->sender_id, slot->instruction);

    // return the slot to the pool
    pool_free(cons_args->pool, h);
  }
  return NULL;
}

int main(void) {
  printf("Hello, World!\n");

  printf("sizeof Message:     %zu\n", sizeof(Message));
  printf("offset instruction: %zu\n", offsetof(Message, instruction));
  printf("offset type:        %zu\n", offsetof(Message, type));
  printf("offset sender_id:        %zu\n", offsetof(Message, sender_id));

  Channel chan;
  RingBuffer rings[2];
  static const int CAPACITY = 10;
  u8 memory[2 * CAPACITY * sizeof(u32)] = {0};

  Pool pool;
  pool_init(&pool);

  ch_init(&chan, rings, memory, 2, CAPACITY, sizeof(u32));

  ch_print(&chan);

  ProducerArgs args = {.rb = &chan.bufs[0], .sender_id = 99, .pool = &pool};
  ProducerArgs args_2 = {.rb = &chan.bufs[1], .sender_id = 43, .pool = &pool};
  ConsumerArgs cons_args = {.ch = &chan, .pool = &pool};

  pthread_t thread;
  pthread_t thread_2;
  pthread_t thread_3;
  pthread_create(&thread, NULL, producer, &args);
  pthread_create(&thread_2, NULL, producer, &args_2);
  pthread_create(&thread_3, NULL, consumer, &cons_args);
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
