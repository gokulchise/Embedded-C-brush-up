#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdatomic.h>
#include <threads.h>
#include <limits.h>
typedef enum
{
    FREE,FILL,READY,READ
} Owner;
typedef struct
{
    Owner state[2];
    uint16_t value[2];
} Buffers;
bool begin(Buffers *b,unsigned i);
bool publish(Buffers *b,unsigned i,uint16_t v);
bool acquire(Buffers *b,unsigned i,uint16_t *out);
bool release(Buffers *b,unsigned i);
#endif
