#include <include/message.h>

const char *message_type_str(MessageType type) {
  switch (type) {
  case DRAWCOMMAND:
    return "DRAWCOMMAND";
  case AUDIO:
    return "AUDIO";
  case NETCMD:
    return "NETCMD";
  default:
    return "UNKNOWN";
  }
}
