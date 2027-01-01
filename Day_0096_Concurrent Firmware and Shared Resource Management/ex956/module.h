#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdatomic.h>
#include <threads.h>
#include <limits.h>
enum
{
    CAP=8
};
typedef struct
{
    unsigned source,seq;
} Event;
typedef struct
{
    mtx_t lock;
    Event a[CAP];
    size_t head,n;
    bool closed;
} Queue;
bool init(Queue *q);
bool post(Queue *q,Event e);
bool pop(Queue *q,Event *out);
void close_queue(Queue *q);
void destroy(Queue *q);
#endif
