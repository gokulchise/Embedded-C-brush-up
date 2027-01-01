#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { unsigned left; } Quota;
void reset(Quota *q,unsigned budget);
bool reserve(Quota *q,unsigned units);
#endif
