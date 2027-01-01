#include "module.h"
#include <string.h>

bool transition(State *s,Event e)
{
    if(!s || (unsigned)*s>3 || (unsigned)e>5) return false;
    static const int next[4][6]={{1,-1,-1,-1,3,-1},{-1,0,2,-1,-1,-1},{-1,-1,-1,0,-1,-1},{-1,-1,-1,-1,-1,0}};
    int n=next[*s][e]; if(n<0) return false;
    *s=(State)n; return true;
}
