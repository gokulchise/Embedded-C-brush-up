#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { unsigned calls; bool allow; } Mock;
static bool mock(void *ctx,const uint8_t *a,size_t n,const uint8_t *b,size_t m)
{Mock *s=ctx;++s->calls;assert(n==2 && m==1 && a[0]==1 && b[0]==3);return s->allow;}
int main(void)
{
    /* mock verifier defined above main */
    uint8_t a[]={1,2},b[]={3}; Mock m={0};
    assert(!eligible(NULL,&m,a,2,b,1));assert(!eligible(mock,&m,a,0,b,1));assert(m.calls==0);
    assert(!eligible(mock,&m,a,2,b,1));m.allow=true;assert(eligible(mock,&m,a,2,b,1));assert(m.calls==2);
    puts("Verifier absent, invalid input, reject and accept: PASS");
    return 0;
}
