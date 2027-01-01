#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef bool (*Save)(void *,uint16_t);
typedef struct { uint16_t desired,durable; } Store;
bool request(Store *s,uint16_t v);
bool flush(Store *s,Save save,void *ctx);
#endif
