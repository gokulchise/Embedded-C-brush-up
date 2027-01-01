#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
uint16_t crc(const uint8_t *,size_t);
bool decode(const uint8_t *a,size_t n,uint8_t unit,unsigned qty,uint16_t *out);
#endif
