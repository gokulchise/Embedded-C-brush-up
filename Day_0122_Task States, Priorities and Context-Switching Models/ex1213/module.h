#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint32_t r[8]; } Context;
bool exchange(Context *cpu,Context *old,const Context *next);
#endif
