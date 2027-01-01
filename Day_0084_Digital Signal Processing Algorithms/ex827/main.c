#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

static void remove_dc(const double a[8],double out[8])
{
    double m=0;for(size_t i=0;i<8;++i)m+=a[i];m/=8;
    for(size_t i=0;i<8;++i)out[i]=a[i]-m;
}
int main(void)
{
    const double a[8]={9,10,11,10,9,10,11,10};double o[8];remove_dc(a,o);double s=0;
    for(size_t i=0;i<8;++i){assert(o[i]==a[i]-10);s+=o[i];}assert(s==0);puts("DC=10; zero-mean output: PASS");return 0;
}
