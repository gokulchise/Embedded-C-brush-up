#ifndef EX1066_MODULE_H
#define EX1066_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { uint16_t target,duty; bool fault,locked,running; } Actuator;
bool command(Actuator *a,uint16_t target);
bool start(Actuator *a);
void stop(Actuator *a);
void fault(Actuator *a,bool active);
bool reset(Actuator *a);
uint16_t step(Actuator *a);
#endif
