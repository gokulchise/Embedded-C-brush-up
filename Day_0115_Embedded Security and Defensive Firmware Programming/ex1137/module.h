#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool extent(size_t count, size_t width, size_t header, size_t *out);
#endif
