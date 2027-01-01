#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef bool (*Send)(void *,uint16_t);
typedef struct
{
    uint16_t data[4];
    unsigned head,n;
}
Queue;
typedef struct
{
    Queue input,output;
    uint32_t rejected;
}
Pipeline;
bool acquire(Pipeline *p,uint16_t raw);
bool process(Pipeline *p);
bool transmit(Pipeline *p,Send send,void *ctx);
#endif
