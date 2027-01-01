#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
uint16_t crc(const uint8_t *,size_t);
bool exception(uint8_t unit,uint8_t fn,uint8_t code,uint8_t out[5]);
#endif
