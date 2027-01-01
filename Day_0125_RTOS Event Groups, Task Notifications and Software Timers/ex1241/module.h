#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint32_t stamp,delay;
    bool armed;
}
Timer;
bool arm(Timer *t,uint32_t now,uint32_t delay);
void cancel(Timer *t);
bool poll(Timer *t,uint32_t now);
#endif
