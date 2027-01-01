#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef struct { uint32_t max, overruns; } Stats;
bool record(Stats *s,uint32_t start,uint32_t end,uint32_t budget);
#endif
