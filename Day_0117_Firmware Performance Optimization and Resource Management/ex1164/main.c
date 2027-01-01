#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned h=0;h<8;++h) for(unsigned n=0;n<=8;++n) for(unsigned b=0;b<=9;++b) for(unsigned cap=0;cap<=8;++cap) {
        Queue q={{0,1,2,3,4,5,6,7},h,n}; uint8_t a[8]={0}; unsigned got=99,k=n<b?n:b;
        assert(drain(&q,b,a,cap,&got)==(k<=cap));
        if(k<=cap) { assert(got==k && q.n==n-k && q.head==(h+k)%8); for(unsigned i=0;i<k;++i) assert(a[i]==(h+i)%8); }
        else assert(q.n==n && q.head==h && got==99);
    }
    puts("6480 bounded FIFO cases: PASS");
    return 0;
}
