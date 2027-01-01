#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

typedef struct { uint16_t value; uint32_t rev; } Config;
bool commit(Config *c,uint32_t expected,uint16_t v);
#endif
