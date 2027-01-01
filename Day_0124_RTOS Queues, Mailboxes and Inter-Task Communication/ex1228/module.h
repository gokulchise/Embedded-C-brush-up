#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint8_t a[4];
    unsigned head,n;
}
Queue;
bool send(Queue *q,uint8_t v,bool urgent);
bool receive(Queue *q,uint8_t *out);
#endif
