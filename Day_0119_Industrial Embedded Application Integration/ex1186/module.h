#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { STOPPED,RUNNING,FAULT } State;
typedef struct { State state; bool pump,valid; uint32_t stamp; uint16_t level; } Tank;
bool observe(Tank *t,uint32_t now,bool valid,uint16_t level,bool trip);
bool start(Tank *t,uint32_t now);
void stop(Tank *t);
bool reset(Tank *t,uint32_t now);
void service(Tank *t,uint32_t now);
#endif
