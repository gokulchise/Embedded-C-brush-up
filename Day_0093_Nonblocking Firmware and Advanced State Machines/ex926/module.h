#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef enum { BUS_WAIT, BUS_OK, BUS_ERROR } BusResult;
typedef bool (*Begin)(void *);
typedef BusResult (*Poll)(void *,uint16_t *);
typedef void (*Cancel)(void *);
typedef struct { Begin begin; Poll poll; Cancel cancel; void *ctx; } Bus;
typedef enum { IDLE, WAITING, COMPLETE, ERROR, TIMEOUT } State;
typedef struct { Bus bus; State state; uint32_t stamp; uint16_t raw; bool valid; } Service;
bool request(Service *s,uint32_t now);
State step(Service *s,uint32_t now);
#endif
