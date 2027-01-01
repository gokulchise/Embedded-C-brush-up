#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    static const int table[4][5]={{1,-1,-1,3,-1},{-1,2,-1,3,-1},{-1,-1,1,3,-1},{-1,-1,-1,3,0}};
    for(unsigned i=0;i<4;++i) for(unsigned j=0;j<5;++j) { State s=(State)i; int expected=table[i][j]; assert(transition(&s,(Event)j)==(expected>=0)); assert((unsigned)s==(expected>=0?(unsigned)expected:i)); }
    puts("20 lifecycle transitions: PASS");
    return 0;
}
