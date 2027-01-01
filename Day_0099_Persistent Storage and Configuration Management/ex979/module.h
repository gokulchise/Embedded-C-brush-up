#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

uint16_t crc16(const uint8_t *a,size_t n);
void encode(uint16_t v,uint8_t out[4]);
bool decode(const uint8_t a[4],uint16_t *out);
#endif
