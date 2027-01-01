#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

enum { CAP=4 };
typedef struct { unsigned a[CAP]; size_t head,n; } Queue;
bool push(Queue *q,unsigned v);
bool pop(Queue *q,unsigned *v);
#endif
