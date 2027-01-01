#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef struct { unsigned a[4]; size_t head,n; uint8_t lost; } Queue;
bool post(Queue *q,unsigned v);
bool pop(Queue *q,unsigned *out);
uint8_t take_lost(Queue *q);
#endif
