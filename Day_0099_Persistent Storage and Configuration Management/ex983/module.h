#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

typedef bool (*Save)(void *,uint16_t);
typedef struct { uint16_t value; uint32_t stamp; bool dirty; } Store;
void change(Store *s,uint16_t value,uint32_t now);
bool step(Store *s,uint32_t now,Save save,void *ctx);
#endif
