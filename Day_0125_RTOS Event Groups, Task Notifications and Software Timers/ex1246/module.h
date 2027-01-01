#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint32_t phase,period,count;
    bool active,repeat;
}
Timer;
typedef struct
{
    Timer timer[3];
}
Service;
bool arm(Service *s,unsigned id,uint32_t now,uint32_t period,bool repeat);
void cancel(Service *s,unsigned id);
void poll(Service *s,uint32_t now);
uint32_t take(Service *s,unsigned id);
#endif
