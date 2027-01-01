#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <threads.h>
typedef struct
{
    mtx_t lock;
    uint32_t gen;
    bool held;
}
Lease;
bool init(Lease *l);
bool acquire(Lease *l,uint32_t *t);
bool release(Lease *l,uint32_t t);
#endif
