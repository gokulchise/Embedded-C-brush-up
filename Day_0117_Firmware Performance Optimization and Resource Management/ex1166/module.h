#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef void (*Run)(void *,unsigned);
typedef struct { unsigned pending[3],next; } Scheduler;
bool submit(Scheduler *s,unsigned id,unsigned n);
unsigned dispatch(Scheduler *s,unsigned budget,Run run,void *ctx);
#endif
