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
bool read(Queue *q,uint16_t *out,unsigned count,bool consume);
#endif
