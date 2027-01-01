#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

size_t program_prefix(uint8_t f[4],const uint8_t a[4],size_t budget);
#endif
