#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef struct { uint32_t stamp[4]; unsigned seen; uint32_t suppressed; } Limiter;
bool admit(Limiter *l,unsigned id,uint32_t now);
#endif
