#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

typedef struct { uint16_t a,b; } Config;
bool encode(Config c, uint8_t *out, size_t n);
bool decode(const uint8_t *in, size_t n, Config *out);
#endif
