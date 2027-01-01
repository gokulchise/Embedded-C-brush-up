#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

enum { CAP=4 };
typedef struct { unsigned a[CAP], head, n; uint32_t lost; } Log;
void append(Log *l,unsigned id);
bool read_log(const Log *l,unsigned i,unsigned *out);
#endif
