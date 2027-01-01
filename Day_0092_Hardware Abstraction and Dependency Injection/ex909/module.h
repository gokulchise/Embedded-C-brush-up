#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef uint32_t (*Now)(void *);
typedef struct { Now now; void *ctx; } Clock;
bool expired(const Clock *c,uint32_t start,uint32_t delay);
#endif
