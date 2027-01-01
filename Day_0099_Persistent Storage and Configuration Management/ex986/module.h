#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

typedef struct { uint16_t threshold,period; } Config;
uint16_t crc16(const uint8_t *,size_t);
bool encode(Config c,uint8_t out[7]);
bool restore(const uint8_t *a,size_t n,Config *out);
#endif
