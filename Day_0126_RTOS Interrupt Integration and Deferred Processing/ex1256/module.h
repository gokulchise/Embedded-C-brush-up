#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef void (*Line)(void *,const uint8_t *,unsigned);
typedef struct
{
    uint8_t fifo[8],line[4];
    unsigned head,n,len;
    bool overflow,discard;
}
Pipeline;
bool isr_byte(Pipeline *p,uint8_t v);
unsigned service(Pipeline *p,unsigned budget,Line line,void *ctx);
#endif
