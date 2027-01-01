#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { SIZE=7 };
typedef struct { uint8_t id,seq; uint16_t raw; } Reading;
bool encode(Reading r,uint8_t *out,size_t cap);
bool decode(const uint8_t *a,size_t n,Reading *out);

#endif
