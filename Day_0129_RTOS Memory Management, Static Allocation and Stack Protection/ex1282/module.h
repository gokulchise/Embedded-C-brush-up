#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    unsigned used[3],total;
}
Quota;
bool take(Quota *q,unsigned id,unsigned n);
bool release(Quota *q,unsigned id,unsigned n);
#endif
