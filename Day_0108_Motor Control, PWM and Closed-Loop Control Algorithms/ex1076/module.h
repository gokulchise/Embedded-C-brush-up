#ifndef EX1076_MODULE_H
#define EX1076_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef enum { STOPPED,RUNNING,LOCKED } State;
typedef struct { State state; uint16_t target,duty; int32_t integral; } Motor;
bool start(Motor *m,uint16_t target);
void stop(Motor *m);
bool reset(Motor *m,bool healthy);
uint16_t step(Motor *m,bool valid,uint16_t speed);
#endif
