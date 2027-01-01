#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { uint8_t board, version; uint16_t length, crc; } Manifest;
bool decode(const uint8_t *a, size_t n, Manifest *out);
#endif
