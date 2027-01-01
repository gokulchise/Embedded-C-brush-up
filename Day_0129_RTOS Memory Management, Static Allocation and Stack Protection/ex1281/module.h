#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint32_t gen[4];
    unsigned used;
}
Pool;
typedef struct
{
    unsigned id;
    uint32_t gen;
}
Token;
bool take(Pool *p,Token *t);
bool release(Pool *p,Token t);
#endif
