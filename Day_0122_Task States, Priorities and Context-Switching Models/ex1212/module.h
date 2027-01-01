#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool watermark(const uint8_t *stack,size_t n,size_t *unused);
#endif
