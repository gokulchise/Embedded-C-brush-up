#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef bool (*Read)(void *,uint16_t *);
typedef struct { uint16_t value; bool valid; } Cache;
bool update(Cache *c,Read f,void *ctx);
#endif
