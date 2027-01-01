#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef struct { bool valid; unsigned id; uint32_t tick; } First;
bool capture(First *f,unsigned id,uint32_t tick);
void clear(First *f);
#endif
