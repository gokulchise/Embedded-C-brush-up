#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned m=0;m<16;++m)for(unsigned id=0;id<6;++id)for(unsigned a=0;a<2;++a)
    {
        Votes v=
        {
            m
        };
        assert(vote(&v,id,a!=0)==(id<4));
        unsigned r=m;
        if(id<4)r=a?r|(1U<<id):r&~(1U<<id);
        assert(v.votes==r&&deep(&v)==(r==0));
    }
    puts("192 resource vote cases: PASS");
    return 0;
}
