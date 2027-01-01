#ifndef EX1084_MODULE_H
#define EX1084_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { uint32_t load; } Thermal;
bool step(Thermal *t,unsigned current);
#endif
