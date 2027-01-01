#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef void (*Callback)(void *,unsigned);
typedef struct { Callback fn; void *ctx; bool busy; } Dispatcher;
bool bind(Dispatcher *d,Callback fn,void *ctx);
bool emit(Dispatcher *d,unsigned value);
#endif
