#ifndef EX1041_MODULE_H
#define EX1041_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef size_t (*Burst)(void *,uint8_t *,size_t);
typedef struct { int32_t x,y,z; } Axes;
bool acquire(Burst f,void *ctx,Axes *out);
#endif
