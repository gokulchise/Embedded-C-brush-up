#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

size_t encode(uint32_t v,uint8_t out[4]);
bool decode(const uint8_t *a,size_t n,uint32_t *out,size_t *used);
#endif
