#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include <include/message.h>
#include <include/ring.h>
#include <include/types.h>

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

  return 0;
}
