#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Wrap-safe earliest-deadline selection */
static bool select_deadline(const uint32_t *d,size_t n,uint32_t now,size_t *out){
    if(!n||!out||!d)return false;
    size_t best=0;uint32_t dist=UINT32_MAX;
    for(size_t i=0;i<n;i++){uint32_t dt=d[i]-now;
        if(dt>=UINT32_C(0x80000000))return false;
        if(dt<dist){dist=dt;best=i;}}
    *out=best;return true;
}

int main(void)
{
uint32_t now=UINT32_MAX-4,d[]={now+9U,now+2U,now+6U};size_t i=99;
assert(select_deadline(d,3,now,&i)&&i==1);d[2]=now-1U;assert(!select_deadline(d,3,now,&i)&&i==1);
puts("Wrap-safe earliest deadline and invalid rollback: PASS");
return 0;
}
