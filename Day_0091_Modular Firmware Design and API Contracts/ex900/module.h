#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef struct { uint16_t low,high,period; } Config;
bool config_commit(Config *dst, const Config *candidate);
#endif
