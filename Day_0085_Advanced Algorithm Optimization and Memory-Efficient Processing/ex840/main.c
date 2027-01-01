#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Checked signed delta encoding */
typedef struct { int16_t first; int8_t d[7]; size_t n; } Delta;
static bool encode(const int16_t *a,size_t n,Delta *out){
    if(!a||!out||!n||n>8)return false;
    Delta t={.first=a[0],.n=n};
    for(size_t i=1;i<n;i++){int32_t d=(int32_t)a[i]-a[i-1];
        if(d<INT8_MIN||d>INT8_MAX)return false;
        t.d[i-1]=(int8_t)d;}
    *out=t;return true;
}
static bool decode(const Delta *d,int16_t out[8]){
    if(!d||!out||!d->n||d->n>8)return false;
    int16_t t[8]={d->first};
    for(size_t i=1;i<d->n;i++){int32_t v=(int32_t)t[i-1]+d->d[i-1];
        if(v<INT16_MIN||v>INT16_MAX)return false;
        t[i]=(int16_t)v;}
    memcpy(out,t,d->n*sizeof *out);return true;
}

int main(void)
{
int16_t a[]={1000,1005,999,1001},b[8]={0}; Delta d;
assert(encode(a,4,&d)&&decode(&d,b)&&!memcmp(a,b,sizeof a));
int16_t bad[]={0,128};assert(!encode(bad,2,&d)&&d.first==1000);
Delta corrupt={.first=INT16_MAX,.d={1},.n=2};assert(!decode(&corrupt,b)&&b[0]==1000);
puts("Delta round-trip and overflow rollback: PASS");
return 0;
}
