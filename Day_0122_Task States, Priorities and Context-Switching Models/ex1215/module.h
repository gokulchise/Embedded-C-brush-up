#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { unsigned base[3],effective[3]; } Priority;
bool init(Priority *p,const unsigned base[3]);
bool boost(Priority *p,unsigned id,unsigned value);
bool clear(Priority *p,unsigned id);
int choose(const Priority *p,unsigned ready);
#endif
