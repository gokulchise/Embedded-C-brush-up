#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdatomic.h>
typedef struct
{
    atomic_uint flags;
}
Events;
void post(Events *e,unsigned mask);
unsigned take(Events *e);
#endif
