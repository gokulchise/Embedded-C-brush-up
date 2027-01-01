#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdatomic.h>
typedef struct
{
    atomic_uint count;
}
Counter;
void post(Counter *c);
unsigned take(Counter *c);
#endif
