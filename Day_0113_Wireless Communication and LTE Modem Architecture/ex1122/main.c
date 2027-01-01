#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static size_t writer(void *ctx,const char *a,size_t n){(void)a;size_t k=*(size_t*)ctx;return n<k?n:k;}
static size_t invalid(void *ctx,const char *a,size_t n){(void)a;(void)n;return *(size_t*)ctx;}

int main(void)
{
    for(size_t n=1;n<=16;++n) for(size_t chunk=1;chunk<=4;++chunk){Tx t={"0123456789abcdef",n,0}; size_t calls=0; while(step(&t,writer,&chunk)==PENDING) assert(++calls<16); assert(t.used==n);}
    size_t bad=5; Tx t={"AT",2,0}; assert(step(&t,invalid,&bad)==BAD&&t.used==0); puts("64 transmit configurations; invalid progress: PASS");
    return 0;
}
