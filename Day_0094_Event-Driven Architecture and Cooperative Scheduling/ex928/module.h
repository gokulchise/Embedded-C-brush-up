#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef struct { uint32_t pending; } Events;
bool post(Events *e,unsigned id);
uint32_t take(Events *e,uint32_t mask);
#endif
