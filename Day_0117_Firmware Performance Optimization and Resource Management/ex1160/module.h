#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool reserve(size_t *used,size_t n,size_t align,size_t *offset);
#endif
