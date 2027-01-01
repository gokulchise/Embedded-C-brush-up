#include "module.h"

Choice choose(Policy *p,bool urgent,bool ordinary)
{
    if(!ordinary) { p->streak=0; return urgent?URGENT:NONE; }
    if(!urgent || p->streak==3) { p->streak=0; return ORDINARY; }
    ++p->streak; return URGENT;
}
