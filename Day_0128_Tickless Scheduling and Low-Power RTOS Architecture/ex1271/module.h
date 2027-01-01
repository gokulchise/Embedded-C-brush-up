#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    unsigned votes;
}
Votes;
bool vote(Votes *v,unsigned id,bool active);
bool deep(const Votes *v);
#endif
