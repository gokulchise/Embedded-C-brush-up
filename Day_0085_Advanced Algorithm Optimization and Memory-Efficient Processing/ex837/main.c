#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Fused sensor statistics */
typedef struct { int32_t sum; int16_t min,max; } Stats;
static bool stats(const int16_t *a,size_t n,Stats *out){
    if (!a || !out || !n || n>256) return false;
    Stats s={0,a[0],a[0]};
    for(size_t i=0;i<n;i++){int16_t v=a[i]; s.sum+=v;
        if(v<s.min)s.min=v;
        if(v>s.max)s.max=v;
    }
    *out=s; return true;
}

int main(void)
{
int16_t a[]={5,-2,9,4}; Stats s={0};
assert(stats(a,4,&s)&&s.sum==16&&s.min==-2&&s.max==9);
assert(!stats(a,0,&s)&&s.sum==16);
printf("sum=%ld min=%d max=%d; PASS\n",(long)s.sum,(int)s.min,(int)s.max);
return 0;
}
