#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef struct { uint32_t token; bool busy, valid; uint16_t value; } Tx;
bool begin(Tx *t, uint32_t *token);
bool finish(Tx *t, uint32_t token, uint16_t value);
void cancel(Tx *t);
#endif
