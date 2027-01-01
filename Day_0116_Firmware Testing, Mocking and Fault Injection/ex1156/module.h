#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef bool (*Read)(void *,uint16_t *);
typedef struct { uint32_t last,stamp; uint16_t value; unsigned failures; bool valid,locked; } Service;
typedef enum { IDLE, OK, ERROR, LOCKED } Result;
Result step(Service *s,uint32_t now,Read f,void *ctx);
bool latest(const Service *s,uint32_t now,uint16_t *out);
void reset(Service *s,uint32_t now);
#endif
