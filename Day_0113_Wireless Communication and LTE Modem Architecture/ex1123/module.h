#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { IDLE, WAIT, DONE, QUARANTINE } State;
typedef struct { State state; uint32_t stamp; } Cmd;
bool start(Cmd *c,uint32_t now);
State poll(Cmd *c,uint32_t now,bool final_ok);
bool resync(Cmd *c,bool verified);
#endif
