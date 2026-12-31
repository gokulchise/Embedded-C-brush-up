#ifndef SUPERVISOR_H
#define SUPERVISOR_H
#include <stdbool.h>
#include <stdint.h>
typedef enum { SUP_IDLE,SUP_BUSY,SUP_CANCELLING,SUP_DONE,SUP_FAILED } SupState;
typedef struct { SupState state; uint64_t id; uint32_t start,timeout; unsigned remaining,last_good; bool has_value; } Supervisor;
bool Supervisor_Start(Supervisor *,uint32_t,uint32_t,unsigned);
void Supervisor_Poll(Supervisor *,uint32_t);
bool Supervisor_CancelAck(Supervisor *,uint64_t,uint32_t);
bool Supervisor_Complete(Supervisor *,uint64_t,bool,unsigned);
#endif
