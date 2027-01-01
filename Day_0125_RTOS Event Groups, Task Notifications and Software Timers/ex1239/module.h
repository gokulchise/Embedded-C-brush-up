#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint32_t count;
}
Notify;
void give(Notify *n);
uint32_t take(Notify *n,bool all);
#endif
