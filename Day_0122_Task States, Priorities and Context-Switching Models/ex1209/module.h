#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { READY,BLOCKED,SUSPENDED } State;
typedef struct { State state; uint32_t stamp,duration; } Task;
bool block(Task *t,uint32_t now,uint32_t duration);
bool wake(Task *t,uint32_t now);
#endif
