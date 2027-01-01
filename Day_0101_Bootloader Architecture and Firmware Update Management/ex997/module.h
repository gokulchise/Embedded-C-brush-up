#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

bool fits(uint32_t base, uint32_t size, uint32_t addr, uint32_t len);
#endif
