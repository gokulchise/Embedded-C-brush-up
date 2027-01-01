#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint16_t a[4];
    unsigned head,n;
    uint32_t lost;
}
Queue;
void push(Queue *q,uint16_t value);
bool pop(Queue *q,uint16_t *out);
#endif
