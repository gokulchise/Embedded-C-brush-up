#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    unsigned prescaler,bs1,bs2;
}
Timing;
bool timing(uint32_t clock,uint32_t bitrate,Timing *out);
#endif
