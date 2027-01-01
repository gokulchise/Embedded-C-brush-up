#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { IDLE, WAITING, DONE, FAILED, TIMEOUT, QUARANTINE } State;
typedef enum { BUS_WAIT, BUS_OK, BUS_FAIL } BusResult;
typedef bool (*Begin)(void *,uint32_t);
typedef BusResult (*Poll)(void *,uint32_t *,uint16_t *);
typedef bool (*Cancel)(void *,uint32_t);
typedef struct { Begin begin; Poll poll; Cancel cancel; void *ctx; } Bus;
typedef struct { Bus bus; State state; uint32_t token,stamp; uint16_t value; bool valid; } Link;
bool request(Link *s,uint32_t now);
State step(Link *s,uint32_t now);

#endif
