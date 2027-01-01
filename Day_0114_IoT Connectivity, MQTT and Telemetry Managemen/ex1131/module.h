#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint16_t last, active; } Id;
bool reserve(Id *s,uint16_t *out);
bool release(Id *s,uint16_t id);
#endif
