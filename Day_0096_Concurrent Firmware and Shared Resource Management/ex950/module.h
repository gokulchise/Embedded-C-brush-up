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
    unsigned x,y;
} Pair;
typedef struct
{
    mtx_t lock;
    Pair value;
} Store;
bool init(Store *s);
void write_pair(Store *s,unsigned v);
Pair read_pair(Store *s);
void destroy(Store *s);
#endif
