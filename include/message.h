#pragma once
#include "types.h"

typedef enum { DRAWCOMMAND, AUDIO, NETCMD } MessageType;

typedef struct {
  u32 instruction;
  MessageType type;
  u8 sender_id;

} Message;

const char *message_type_str(MessageType type);
