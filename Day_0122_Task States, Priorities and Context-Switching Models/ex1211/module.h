#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { unsigned quantum,left; } Slice;
bool init(Slice *s,unsigned quantum);
bool tick(Slice *s);
#endif
