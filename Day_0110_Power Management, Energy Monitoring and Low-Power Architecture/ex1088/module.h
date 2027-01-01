#ifndef EX1088_MODULE_H
#define EX1088_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { uint64_t uj; uint32_t rem; } Energy;
bool add(Energy *e,uint32_t uw,uint32_t ms);
#endif
