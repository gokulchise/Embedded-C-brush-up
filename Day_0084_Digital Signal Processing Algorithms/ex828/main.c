#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

typedef struct {int16_t a[4];size_t head,n;int32_t sum;} Filter;
static double step(Filter *f,int16_t x)
{
    if(f->n==4)f->sum-=f->a[f->head];else ++f->n;
    f->a[f->head]=x;f->head=(f->head+1)%4;f->sum+=x;
    return (double)f->sum/(double)f->n;
}
int main(void)
{
    Filter f={0};int16_t a[128];
    for(size_t i=0;i<128;++i){a[i]=(int16_t)((int)(i%17)*11-60);size_t l=i<3?0:i-3;int32_t sum=0;for(size_t j=l;j<=i;++j)sum+=a[j];assert(step(&f,a[i])==(double)sum/(double)(i-l+1));}
    puts("128 rolling averages including startup and wrap: PASS");return 0;
}
