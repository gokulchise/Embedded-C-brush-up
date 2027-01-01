#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint32_t stamp; unsigned tokens; } Limiter;
bool request(Limiter *l,uint32_t now);
#endif
