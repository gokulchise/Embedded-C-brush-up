#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

static int16_t median(int16_t a,int16_t b,int16_t c)
{
    int16_t t;if(a>b){t=a;a=b;b=t;}if(b>c){t=b;b=c;c=t;}if(a>b)b=a;return b;
}
int main(void)
{
    unsigned cases=0;for(int a=-4;a<=4;++a)for(int b=-4;b<=4;++b)for(int c=-4;c<=4;++c){int min=a<b?a:b;min=min<c?min:c;int max=a>b?a:b;max=max>c?max:c;assert(median((int16_t)a,(int16_t)b,(int16_t)c)==a+b+c-min-max);++cases;}
    assert(median(INT16_MIN,0,INT16_MAX)==0);printf("%u triples; signed limits: PASS\n",cases);return 0;
}
