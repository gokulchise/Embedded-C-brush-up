#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef enum
{
    FREE,PRODUCER,QUEUED,CONSUMER
}
State;
typedef struct
{
    State state;
    uint32_t gen;
    uint16_t value;
}
Buffer;
bool acquire(Buffer *b,uint32_t *token);
bool publish(Buffer *b,uint32_t token,uint16_t v);
bool receive(Buffer *b,uint32_t token,uint16_t *out);
bool release(Buffer *b,uint32_t token);
#endif
