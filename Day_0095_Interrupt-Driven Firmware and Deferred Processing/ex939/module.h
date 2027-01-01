#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdatomic.h>
#include <threads.h>
#include <limits.h>
typedef struct
{
    bool enabled;
} Irq;
bool enter(Irq *i);
void leave(Irq *i,bool previous);
#endif
