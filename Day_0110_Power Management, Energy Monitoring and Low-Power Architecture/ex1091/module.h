#ifndef EX1091_MODULE_H
#define EX1091_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { uint64_t uah; uint32_t rem; } Charge;
bool add(Charge *c,uint32_t ma,uint32_t ms);
#endif
