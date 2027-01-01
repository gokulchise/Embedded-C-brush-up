#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef struct { uint16_t value; } Counter;
void counter_reset(Counter *c);
void counter_inc(Counter *c);
#endif
