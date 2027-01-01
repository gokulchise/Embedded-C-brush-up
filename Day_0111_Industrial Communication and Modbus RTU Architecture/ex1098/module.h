#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
uint16_t crc(const uint8_t *,size_t);
bool build(unsigned unit, uint16_t addr, unsigned qty, uint8_t out[8]);
#endif
