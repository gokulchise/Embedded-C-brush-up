#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool slice(const uint8_t *src,size_t len,size_t pos,size_t n,uint8_t *dst,size_t cap);
#endif
