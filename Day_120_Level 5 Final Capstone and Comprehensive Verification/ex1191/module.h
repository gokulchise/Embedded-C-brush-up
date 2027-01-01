#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool encode(unsigned mode,unsigned faults,uint32_t count,uint8_t out[7]);
#endif
