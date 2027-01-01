#ifndef EX1065_MODULE_H
#define EX1065_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { bool fault,locked,run; } Act;
void fault(Act *a,bool on);
bool reset(Act *a);
bool start(Act *a);
void stop(Act *a);
#endif
