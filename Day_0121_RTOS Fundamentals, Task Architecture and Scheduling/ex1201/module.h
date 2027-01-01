#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint32_t stamp,duration; bool pending; } Delay;
bool start(Delay *d,uint32_t now,uint32_t duration);
bool poll(Delay *d,uint32_t now);
#endif
