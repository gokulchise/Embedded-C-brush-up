#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef bool (*Attempt)(void *);
typedef enum { PENDING, SUCCESS, FAILED } State;
typedef struct { State state; unsigned tries; uint32_t stamp, delay; } Retry;
State step(Retry *r, uint32_t now, Attempt f, void *ctx);
#endif
