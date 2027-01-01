#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    Log l={0};unsigned checks=0;
    for(unsigned k=0;k<1000;++k)
    {append(&l,k);unsigned n=k<3?k+1:4;assert(l.n==n);assert(l.lost==k+1-n);
     for(unsigned i=0;i<n;++i){unsigned v=0;assert(read_log(&l,i,&v)&&v==k+1-n+i);++checks;}}
    unsigned out=99;assert(!read_log(&l,4,&out)&&out==99);
    printf("%u chronological log reads: PASS\n",checks);
    return 0;
}
