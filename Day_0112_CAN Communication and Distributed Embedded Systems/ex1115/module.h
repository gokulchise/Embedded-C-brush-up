#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    bool seen;
    uint8_t seq;
    uint32_t missed;
}
Tracker;
bool accept(Tracker *,uint8_t);
#endif
