#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { IDLE, SEND, HOLD, FAULT } State;
typedef struct { State state; uint32_t stamp; bool de; } Port;
bool start(Port *p, uint32_t now);
State step(Port *p, uint32_t now, bool tc);

#endif
