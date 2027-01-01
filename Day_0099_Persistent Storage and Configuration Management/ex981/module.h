#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

typedef struct { uint16_t threshold,period; } Config;
bool migrate(const uint8_t *a,size_t n,Config *out);
#endif
