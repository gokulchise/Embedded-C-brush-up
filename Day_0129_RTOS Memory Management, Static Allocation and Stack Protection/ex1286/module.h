#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    unsigned id;
    uint32_t gen;
}
Token;
typedef enum
{
    FREE,OWNED,QUARANTINED
}
State;
typedef struct
{
    uint32_t low;
    _Alignas(8) uint8_t stack[64];
    uint32_t high,gen;
    State state;
}
Slot;
typedef struct
{
    Slot slots[3];
}
Pool;
bool take(Pool *p,Token *out);
bool audit(Pool *p,Token t);
bool release(Pool *p,Token t);
#endif
