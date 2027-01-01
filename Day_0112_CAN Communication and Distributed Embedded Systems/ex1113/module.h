#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint32_t stamp[4];
    unsigned seen;
}
Nodes;
bool beat(Nodes *,unsigned,uint32_t);
unsigned online(const Nodes *,uint32_t);
#endif
