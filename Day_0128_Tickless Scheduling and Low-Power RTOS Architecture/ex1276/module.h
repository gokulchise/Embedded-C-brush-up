#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint32_t now,phase[3],pending[3];
    unsigned leases;
}
Kernel;
void init(Kernel *k,uint32_t now);
uint32_t plan(const Kernel *k);
bool advance(Kernel *k,uint32_t elapsed);
uint32_t take(Kernel *k,unsigned id);
#endif
