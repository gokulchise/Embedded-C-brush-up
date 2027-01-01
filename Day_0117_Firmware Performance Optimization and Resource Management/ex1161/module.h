#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint32_t gen; bool held; } Lease;
bool acquire(Lease *l,uint32_t *token);
bool release(Lease *l,uint32_t token);
#endif
