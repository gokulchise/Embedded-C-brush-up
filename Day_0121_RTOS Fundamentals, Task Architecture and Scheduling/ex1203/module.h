#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { unsigned remaining; } Budget;
bool reserve(Budget *b,unsigned cost);
void replenish(Budget *b,unsigned limit);
#endif
