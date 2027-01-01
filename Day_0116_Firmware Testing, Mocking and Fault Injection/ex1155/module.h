#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { IDLE, WAIT, DONE, VIOLATION } State;
typedef struct { State state; uint32_t stamp; } Monitor;
bool request(Monitor *m,uint32_t now);
State observe(Monitor *m,uint32_t now,bool completed);
#endif
