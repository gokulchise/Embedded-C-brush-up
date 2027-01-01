#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdatomic.h>
#include <threads.h>
#include <limits.h>
typedef struct
{
    uint32_t gen;
    bool busy,valid;
    uint16_t value;
} Dma;
bool start(Dma *d,uint32_t *token);
bool complete(Dma *d,uint32_t token,uint16_t value);
void cancel_quiesced(Dma *d);
#endif
