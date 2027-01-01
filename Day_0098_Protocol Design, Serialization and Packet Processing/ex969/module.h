#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

uint16_t crc_update(uint16_t crc,const uint8_t *a,size_t n);

#endif
