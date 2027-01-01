#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint16_t raw; bool alarm; uint32_t tick; } Reading;
bool encode(Reading r,uint8_t out[8]);
#endif
