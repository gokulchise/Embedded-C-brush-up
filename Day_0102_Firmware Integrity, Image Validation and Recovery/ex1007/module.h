#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

uint16_t crc16(uint16_t c,const uint8_t *a,size_t n);
bool check(const uint8_t *a,size_t n,uint16_t expected);
#endif
