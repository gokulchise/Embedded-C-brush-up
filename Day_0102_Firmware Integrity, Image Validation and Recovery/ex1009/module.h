#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef bool (*Verify)(void *,const uint8_t *,size_t,const uint8_t *,size_t);
bool eligible(Verify f,void *ctx,const uint8_t *image,size_t n,const uint8_t *manifest,size_t m);
#endif
