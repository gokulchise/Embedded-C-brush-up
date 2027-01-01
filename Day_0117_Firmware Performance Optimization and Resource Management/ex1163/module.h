#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { unsigned pending,next; } Work;
bool post(Work *w,unsigned id);
bool claim(Work *w,unsigned *id);
#endif
