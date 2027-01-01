#ifndef EX1095_MODULE_H
#define EX1095_MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef enum { LOW,HIGH,UNKNOWN } Mode;
typedef enum { APPLIED,REJECTED,UNCERTAIN } Result;
typedef Result (*Apply)(void *,Mode);
typedef struct { Mode mode; unsigned leases; } Clock;
bool change(Clock *c,Mode want,Apply apply,void *ctx);
#endif
