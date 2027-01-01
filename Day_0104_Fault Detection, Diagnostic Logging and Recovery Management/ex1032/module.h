#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef struct { uint16_t voltage,current; uint32_t tick; } Reading;
typedef struct { bool valid; unsigned fault; Reading reading; } Frame;
bool freeze(Frame *f,unsigned id,const Reading *r);
#endif
