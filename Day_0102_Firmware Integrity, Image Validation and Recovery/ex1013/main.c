#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for(unsigned n=0;n<32;++n){Trial t={n};for(unsigned i=0;i<n;++i){unsigned old=t.left;assert(!reserve(&t,false));assert(t.left==old);assert(reserve(&t,true));}assert(!reserve(&t,true));}
    puts("32 attempt budgets; commit failure and exhaustion: PASS");
    return 0;
}
