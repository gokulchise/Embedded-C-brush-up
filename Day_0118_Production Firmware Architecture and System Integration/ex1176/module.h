#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { STOPPED,RUNNING,FAULT } State;
typedef struct { State state; uint16_t raw; bool valid,alarm; uint32_t count; } Controller;
bool start(Controller *c);
void stop(Controller *c);
bool reset(Controller *c,bool healthy);
bool sample(Controller *c,bool valid,uint16_t raw);
bool telemetry(const Controller *c,uint8_t out[4]);
#endif
