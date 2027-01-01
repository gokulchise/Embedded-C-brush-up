#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    unsigned priority;
    uint16_t value;
}
Message;
typedef struct
{
    Message a[4];
    unsigned n;
}
Queue;
bool push(Queue *q,Message m);
bool pop(Queue *q,Message *out);
#endif
