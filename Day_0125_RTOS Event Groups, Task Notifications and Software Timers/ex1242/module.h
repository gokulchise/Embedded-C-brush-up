#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint32_t phase,period;
}
Timer;
uint32_t poll(Timer *t,uint32_t now);
#endif
