#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint16_t data[4];
    unsigned head,n;
}
Queue;
bool send(Queue *q,uint16_t v);
bool receive(Queue *q,uint16_t *out);
#endif
