#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { MAX_RAW=16, MAX_ENC=17 };
bool encode(const uint8_t *a,size_t n,uint8_t *out,size_t cap,size_t *len);
bool decode(const uint8_t *a,size_t n,uint8_t *out,size_t cap,size_t *len);

#endif
