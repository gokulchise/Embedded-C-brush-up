#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint16_t threshold; bool enabled; } Config;
bool decode(Config *c,const uint8_t *a,size_t n);

#endif
