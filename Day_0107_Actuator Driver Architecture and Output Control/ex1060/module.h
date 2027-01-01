#ifndef EX1060_MODULE_H
#define EX1060_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

bool slew(uint16_t current,uint16_t target,uint16_t limit,uint16_t *out);
#endif
