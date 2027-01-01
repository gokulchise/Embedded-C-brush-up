#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint32_t os_hz,lp_hz,rem;
}
Clock;
bool advance(Clock *c,uint32_t delta,uint32_t *ticks);
#endif
