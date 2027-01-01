#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool put_u32(uint8_t *a,size_t n,uint32_t v);
bool get_u32(const uint8_t *a,size_t n,uint32_t *out);

#endif
