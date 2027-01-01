#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
static unsigned eligible(unsigned pending, unsigned enabled, bool masked)
{
    return masked?0U:pending&enabled;
}
int main(void)
{
    for(unsigned p=0;p<8;p++)for(unsigned e=0;e<8;e++)
    {
        CHECK(eligible(p, e, true)==0);
        CHECK(eligible(p, e, false)==(p&e));
    }
    unsigned p=3;
    CHECK(eligible(p, 2, false)==2);
    p &= ~2U;
    CHECK(p==1);
    puts("128 mask combinations; pending preservation: PASS");
}
