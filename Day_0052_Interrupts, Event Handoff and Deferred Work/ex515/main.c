#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
static unsigned pick(unsigned mask, unsigned *next)
{
    for(unsigned i=0;i<4;i++)
    {
        unsigned k=(*next+i)%4;
        if(mask&(1U<<k))
        {
            *next=(k+1)%4;
            return k;
        }
    }
    return 4;
}
int main(void)
{
    unsigned n=0;
    for(unsigned i=0;i<16;i++)CHECK(pick(15, &n)==i%4);
    for(unsigned i=0;i<8;i++)CHECK(pick(10, &n)==(i%2?3U:1U));
    CHECK(pick(0, &n)==4);
    puts("Round-robin full/sparse ready sets and idle: PASS");
}
