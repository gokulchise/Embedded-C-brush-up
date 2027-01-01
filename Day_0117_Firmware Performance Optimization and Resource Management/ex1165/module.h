#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef bool (*Write)(void *,uint16_t);
typedef struct { uint16_t target,applied; bool valid; } Cache;
bool flush(Cache *c,Write write,void *ctx);
#endif
