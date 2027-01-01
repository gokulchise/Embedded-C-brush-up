#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static uint64_t f(unsigned n){return n<2?1:(uint64_t)n*f(n-1);}
static bool calc(unsigned n,uint64_t *out){if(n>20||!out)return false;*out=f(n);return true;}
int main(void){uint64_t e=1,v=0;for(unsigned n=0;n<=20;++n){if(n)e*=n;assert(calc(n,&v)&&v==e);}assert(!calc(21,&v)&&v==e);puts("21 factorial values; overflow rejection: PASS");}

