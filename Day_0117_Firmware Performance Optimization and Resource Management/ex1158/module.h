#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint32_t remaining; } Budget;
bool charge(Budget *b,uint32_t cost);
#endif
