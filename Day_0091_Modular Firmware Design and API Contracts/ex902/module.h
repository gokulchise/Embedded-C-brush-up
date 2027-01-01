#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

typedef struct { uint16_t raw; uint32_t revision; bool valid; } Snapshot;
bool publish(Snapshot *s,uint16_t raw);
bool snapshot(const Snapshot *s,Snapshot *out);
#endif
