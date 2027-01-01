#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef enum
{
    FREE,FILLING,READY,READING
}
State;
typedef struct
{
    State state[2];
    uint16_t value[2];
}
Buffers;
int begin(Buffers *b);
bool complete(Buffers *b,unsigned id,uint16_t value);
bool claim(Buffers *b,unsigned id,uint16_t *out);
bool release(Buffers *b,unsigned id);
#endif
