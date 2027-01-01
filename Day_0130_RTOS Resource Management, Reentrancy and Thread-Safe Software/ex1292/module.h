#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdatomic.h>
typedef struct
{
    atomic_uint credits;
}
Sem;
bool take(Sem *s);
bool give(Sem *s);
#endif
