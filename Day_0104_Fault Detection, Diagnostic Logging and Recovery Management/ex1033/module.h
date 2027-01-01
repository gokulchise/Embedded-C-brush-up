#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef enum { WAITING, RECOVERED, LOCKED } State;
typedef struct { uint32_t stamp,delay; unsigned attempts; State state; } Recovery;
typedef bool (*Attempt)(void *);
void start(Recovery *r,uint32_t now);
State step(Recovery *r,uint32_t now,Attempt f,void *ctx);
#endif
