#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

uint16_t crc16(const uint8_t *,size_t);
void make(uint16_t v,uint8_t a[5]);
bool recover(const uint8_t a[5],uint16_t *out);
#endif
