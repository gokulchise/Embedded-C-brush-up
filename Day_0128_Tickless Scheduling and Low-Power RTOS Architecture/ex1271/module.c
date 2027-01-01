#include "module.h"
#include <string.h>
bool vote(Votes *v,unsigned id,bool active)
{
    if(!v||id>=4)return false;
    unsigned bit=1U<<id;
    v->votes=active?v->votes|bit:v->votes&~bit;
    return true;
}
bool deep(const Votes *v)
{
    return v&&v->votes==0;
}
