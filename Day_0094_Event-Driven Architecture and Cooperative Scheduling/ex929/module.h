#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef void (*Handler)(void *,unsigned);
typedef struct { Handler f; void *ctx; unsigned mask; } Subscriber;
typedef struct { Subscriber a[3]; size_t n; bool busy; } Broker;
bool subscribe(Broker *b,Subscriber s);
bool publish(Broker *b,unsigned event);
#endif
