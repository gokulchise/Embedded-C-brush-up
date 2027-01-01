#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef bool (*Verify)(void *,const uint8_t *,size_t,const uint8_t *,size_t);
bool decode(const uint8_t *a,size_t n,const uint8_t *tag,size_t m,Verify f,void *ctx,uint8_t *out);
#endif
