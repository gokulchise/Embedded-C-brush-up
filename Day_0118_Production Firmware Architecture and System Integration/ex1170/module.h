#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint16_t low,high; uint32_t rev; } Config;
bool update(Config *c,uint32_t expected,uint16_t low,uint16_t high);
#endif
