#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

bool fresh(uint32_t now, uint32_t stamp, uint32_t limit);
#endif
