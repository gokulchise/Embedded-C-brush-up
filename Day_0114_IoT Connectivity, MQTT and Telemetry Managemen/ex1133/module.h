#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { WAIT,PING,RECONNECT } Result;
typedef struct { uint32_t tx,ping; bool waiting,failed; } Keep;
Result service(Keep *k,uint32_t now);
void sent(Keep *k,uint32_t now,bool ping);
void response(Keep *k);
#endif
