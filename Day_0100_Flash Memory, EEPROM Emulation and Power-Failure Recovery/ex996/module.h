#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

enum { SLOT = 7 };
typedef struct { uint16_t gen,value; } Record;
uint16_t crc16(const uint8_t *,size_t);
void encode(Record r,uint8_t a[SLOT]);
bool decode(const uint8_t a[SLOT],Record *out);
/* -1: no valid record; -2: ambiguous or conflicting generations. */
int select_slot(const uint8_t a[SLOT],const uint8_t b[SLOT],Record *out);
typedef struct { uint8_t a[SLOT], b[SLOT]; } Store;
/* budget: one whole modeled erase or one byte program per unit. */
bool save(Store *s,uint16_t value,size_t budget);
bool load(const Store *s,Record *out);
#endif
