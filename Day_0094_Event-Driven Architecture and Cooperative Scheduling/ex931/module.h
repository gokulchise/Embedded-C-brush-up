#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef struct { uint32_t last,period; } Periodic;
uint32_t due(Periodic *p,uint32_t now);
#endif
