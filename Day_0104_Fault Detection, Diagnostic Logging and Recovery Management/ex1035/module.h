#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef struct { uint8_t cause; uint16_t count; } Record;
void encode(Record r,uint8_t a[5]);
bool decode(const uint8_t a[5],Record *out);
#endif
