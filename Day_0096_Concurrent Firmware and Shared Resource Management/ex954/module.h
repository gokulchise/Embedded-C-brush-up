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
    mtx_t m;
    uint32_t gen;
    bool held;
} Lease;
bool init(Lease *l);
bool acquire(Lease *l,uint32_t *token);
bool release(Lease *l,uint32_t token);
void destroy(Lease *l);
#endif
