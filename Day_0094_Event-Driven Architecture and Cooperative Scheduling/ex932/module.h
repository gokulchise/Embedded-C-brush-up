#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef struct { unsigned a[4]; size_t h,n; } Queue;
typedef void (*Handle)(void *,unsigned);
bool post(Queue *q,unsigned v);
size_t run(Queue *q,size_t budget,Handle f,void *ctx);
#endif
