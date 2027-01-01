#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { READY,BLOCKED,SUSPENDED } State;
typedef struct { State state; uint32_t stamp,duration; uint32_t ran; } Task;
typedef struct { Task task[3]; uint32_t now; unsigned cursor; } Kernel;
bool delay(Kernel *k,unsigned id,uint32_t duration);
bool suspend(Kernel *k,unsigned id);
bool resume(Kernel *k,unsigned id);
int tick(Kernel *k);
#endif
