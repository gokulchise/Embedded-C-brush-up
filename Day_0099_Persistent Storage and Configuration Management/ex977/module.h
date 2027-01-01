#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

typedef struct { uint16_t low, high, period; } Config;
bool configure(Config *dst, Config candidate);
#endif
