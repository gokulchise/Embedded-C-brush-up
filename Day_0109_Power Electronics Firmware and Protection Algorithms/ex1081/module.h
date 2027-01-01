#ifndef EX1081_MODULE_H
#define EX1081_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef enum { IDLE,WAIT,READY,FAULT } State;
typedef struct { State state; uint32_t stamp; unsigned count; } Precharge;
bool start(Precharge *p,uint32_t now);
State step(Precharge *p,uint32_t now,bool valid,unsigned percent);
void reset(Precharge *p);
#endif
