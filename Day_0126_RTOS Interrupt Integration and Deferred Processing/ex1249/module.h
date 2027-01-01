#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdatomic.h>
typedef struct
{
    uint8_t data[8];
    atomic_uint head,tail;
}
Ring;
void init(Ring *r);
bool push(Ring *r,uint8_t v);
bool pop(Ring *r,uint8_t *out);
#endif
