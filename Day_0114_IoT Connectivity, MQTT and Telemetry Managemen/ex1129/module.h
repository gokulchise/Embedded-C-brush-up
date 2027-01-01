#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

size_t publish(const uint8_t *p,size_t n,uint8_t *out,size_t cap);
#endif
