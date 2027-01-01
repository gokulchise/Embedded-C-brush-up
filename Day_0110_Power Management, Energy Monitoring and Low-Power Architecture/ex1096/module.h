#ifndef EX1096_MODULE_H
#define EX1096_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { uint64_t uj; uint32_t rem,stamp,uw; bool valid; } Monitor;
bool sample(Monitor *m,uint32_t now,bool valid,uint32_t uw);
bool may_sleep(const Monitor *m,uint32_t now,bool pending,unsigned leases);
#endif
