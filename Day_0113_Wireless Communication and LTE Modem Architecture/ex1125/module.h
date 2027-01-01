#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { unsigned data[4], head,n; uint32_t lost; } Queue;
bool push(Queue *q,unsigned v);
bool pop(Queue *q,unsigned *out);
#endif
