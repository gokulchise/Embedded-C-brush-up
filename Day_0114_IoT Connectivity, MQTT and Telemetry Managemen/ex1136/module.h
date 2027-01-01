#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint16_t id,raw; bool dup; } Publish;
typedef struct { uint16_t data[4],last,id; unsigned head,n; bool online,sent,dup; } Outbox;
bool enqueue(Outbox *o,uint16_t raw);
void connect(Outbox *o,bool resumed);
void disconnect(Outbox *o);
bool next(Outbox *o,Publish *p);
bool ack(Outbox *o,uint16_t id);
#endif
