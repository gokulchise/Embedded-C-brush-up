#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint32_t last; } Replay;
bool admit(Replay *r,uint32_t seq,bool verified,bool committed);
#endif
