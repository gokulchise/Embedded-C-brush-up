#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Weighted round-robin slots */
static bool choose(unsigned ready,size_t *cursor,unsigned *out){
    static const unsigned order[]={0,1,0,2,1,0};
    for(size_t k=0;k<6;k++){size_t i=(*cursor+k)%6;unsigned ch=order[i];
        if(ready&(1U<<ch)){*out=ch;*cursor=(i+1)%6;return true;}}
    return false;
}

int main(void)
{
size_t c=0;unsigned o,n[3]={0};for(unsigned i=0;i<60;i++){assert(choose(7,&c,&o));++n[o];}
assert(n[0]==30&&n[1]==20&&n[2]==10);for(unsigned i=0;i<12;i++)assert(choose(4,&c,&o)&&o==2);assert(!choose(0,&c,&o));
puts("60 selections: 30/20/10; inactive skip: PASS");
return 0;
}
