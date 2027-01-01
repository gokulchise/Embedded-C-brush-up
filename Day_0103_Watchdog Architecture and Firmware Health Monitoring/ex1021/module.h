#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef struct { uint32_t stamp[4]; unsigned seen; } Monitor;
bool mark(Monitor *m,unsigned id,uint32_t now);
unsigned stale(const Monitor *m,uint32_t now);
#endif
