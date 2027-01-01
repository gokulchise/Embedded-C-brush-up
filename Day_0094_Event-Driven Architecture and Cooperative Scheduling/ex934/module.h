#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef struct { uint32_t stamp[4],duration[4]; unsigned active; } Timers;
bool arm(Timers *t,unsigned id,uint32_t now,uint32_t duration);
bool cancel(Timers *t,unsigned id);
unsigned poll(Timers *t,uint32_t now);
#endif
