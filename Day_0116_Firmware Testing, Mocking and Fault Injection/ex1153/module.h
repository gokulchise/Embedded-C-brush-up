#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { int16_t min,max; int32_t sum; } Stats;
bool stats(const int16_t *a,size_t n,Stats *out);
#endif
