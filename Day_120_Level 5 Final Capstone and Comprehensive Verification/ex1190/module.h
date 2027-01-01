#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { unsigned q[4],head,n; bool lost; } Queue;
bool push(Queue *q,unsigned v);
bool pop(Queue *q,unsigned *v);
#endif
