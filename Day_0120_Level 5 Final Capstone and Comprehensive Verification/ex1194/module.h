#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { STOPPED,RUNNING,FAULT } Mode;
typedef struct { Mode mode; bool fresh,known; uint16_t duty; } Snapshot;
typedef struct { Mode last; bool violation; } Monitor;
bool check(Monitor *m,Snapshot s);
#endif
