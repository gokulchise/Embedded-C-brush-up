#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <threads.h>
typedef struct
{
    mtx_t lock;
    uint32_t a,b;
}
Store;
bool init(Store *s);
bool publish(Store *s,uint32_t v);
bool read_pair(Store *s,uint32_t out[2]);
#endif
