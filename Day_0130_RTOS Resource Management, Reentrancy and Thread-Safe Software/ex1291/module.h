#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <threads.h>
typedef struct
{
    mtx_t locks[2];
    unsigned count;
}
Resources;
bool use_pair(Resources *r,unsigned a,unsigned b);
#endif
