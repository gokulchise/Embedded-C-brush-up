#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { unsigned live,peak; } Usage;
bool adjust(Usage *u,bool allocate,unsigned n);
#endif
