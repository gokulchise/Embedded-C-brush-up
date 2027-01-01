#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Round-robin ready-mask arbitration */
static bool choose(unsigned ready,unsigned *cursor,unsigned *out){
    for(unsigned k=0;k<4;k++){unsigned i=(*cursor+k)%4;
        if(ready&(1U<<i)){*out=i;*cursor=(i+1)%4;return true;}}
    return false;
}

int main(void)
{
unsigned c=0,o=99;for(unsigned i=0;i<40;i++)assert(choose(15,&c,&o)&&o==i%4);
for(unsigned m=0;m<16;m++)for(unsigned i=0;i<4;i++){c=i;o=99;unsigned k=0;while(k<4&&!(m&(1U<<((i+k)%4))))++k;assert(choose(m,&c,&o)==(k<4));if(k<4)assert(o==(i+k)%4);else assert(c==i&&o==99);}
puts("40 fair selections; 64 ready-mask cases: PASS");
return 0;
}
