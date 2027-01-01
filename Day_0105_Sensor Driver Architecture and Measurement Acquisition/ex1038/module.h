#ifndef EX1038_MODULE_H
#define EX1038_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

bool decode(const uint8_t *a, size_t n, int32_t *out);
#endif
