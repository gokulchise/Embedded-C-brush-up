#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    unsigned id;
    bool start;
    uint32_t delay;
}
Command;
typedef struct
{
    Command data[4];
    unsigned head,n;
}
Queue;
bool post(Queue *q,Command c);
bool take(Queue *q,Command *out);
#endif
