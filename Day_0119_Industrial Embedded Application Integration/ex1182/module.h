#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool release(uint32_t now,uint32_t *phase,uint32_t period,uint32_t *missed);
#endif
