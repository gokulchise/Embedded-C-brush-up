#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

typedef enum { OFF, FWD, REV } Direction;
typedef struct { Direction actual, requested; uint32_t since; bool waiting; } Drive;
void request(Drive *d, Direction v, uint32_t now);
void step(Drive *d, uint32_t now);
#endif
