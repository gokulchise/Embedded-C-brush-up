#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    unsigned count;
}
Sem;
bool give(Sem *s);
bool take(Sem *s);
#endif
