#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint32_t gen;
    bool armed;
}
Timer;
bool arm(Timer *t,uint32_t *token);
bool expire(Timer *t,uint32_t token);
void cancel(Timer *t);
#endif
