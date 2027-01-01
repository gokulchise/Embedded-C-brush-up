#ifndef EX1086_MODULE_H
#define EX1086_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { bool healthy,locked,running; uint16_t limit,duty; } Supervisor;
void observe(Supervisor *s,bool valid,unsigned bus,int temp,bool hw);
bool reset(Supervisor *s);
bool start(Supervisor *s);
void stop(Supervisor *s);
bool command(Supervisor *s,uint16_t request);
#endif
