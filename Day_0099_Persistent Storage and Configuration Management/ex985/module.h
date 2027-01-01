#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

typedef bool (*Write)(void *,const uint8_t *,size_t);
typedef bool (*Read)(void *,uint8_t *,size_t);
typedef struct { Write write; Read read; void *ctx; } Backend;
bool persist(Backend b,uint16_t v,bool *dirty);
#endif
