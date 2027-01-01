#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <threads.h>
typedef struct
{
    mtx_t lock;
    unsigned data[4],head,n;
}
Queue;
bool init(Queue *q);
bool send(Queue *q,unsigned v);
bool receive(Queue *q,unsigned *v);
#endif
