#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef struct { uint16_t period; uint32_t rev; } Config;
bool update(Config *c,uint32_t expected,uint16_t period);
#endif
