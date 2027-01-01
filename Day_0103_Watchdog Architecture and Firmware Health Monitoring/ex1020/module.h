#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef struct { uint8_t seq; uint32_t stamp; bool valid; } Heartbeat;
bool beat(Heartbeat *h, uint8_t seq, uint32_t now);
#endif
