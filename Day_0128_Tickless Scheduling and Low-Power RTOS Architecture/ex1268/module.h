#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool counts(uint32_t ticks,uint32_t tick_hz,uint32_t timer_hz,uint32_t max,uint32_t *out);
#endif
