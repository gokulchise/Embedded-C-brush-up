#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint16_t a[4]; unsigned head,n; } Queue;
bool enqueue(Queue *q,uint16_t v);
bool peek(const Queue *q,uint16_t *v);
bool remove_head(Queue *q);
#endif
