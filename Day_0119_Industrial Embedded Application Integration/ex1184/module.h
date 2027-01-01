#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint64_t sum; uint32_t ms; } Average;
bool add(Average *a,uint16_t v,uint32_t ms);
bool mean(const Average *a,uint16_t *out);
#endif
