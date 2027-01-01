#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

enum {N=32};
typedef enum {NONE,TONE400,TONE800,MIXED} Class;
static double bin_power(const double x[N],double mean,size_t k)
{
    double c=2*cos(2*acos(-1.0)*(double)k/N),s1=0,s2=0;
    for(size_t i=0;i<N;++i){double s=x[i]-mean+c*s1-s2;s2=s1;s1=s;}
    return fmax(0,s1*s1+s2*s2-c*s1*s2);
}
static bool classify(const double x[N],Class *out)
{
    if(!x||!out)return false;
    double mean=0;for(size_t i=0;i<N;++i){if(!isfinite(x[i])||fabs(x[i])>4095)return false;mean+=x[i];}mean/=N;
    double a=2*sqrt(bin_power(x,mean,4))/N,b=2*sqrt(bin_power(x,mean,8))/N;
    /* Tiny tolerance handles floating roundoff at the inclusive threshold. */
    unsigned mask=(a>=20-1e-9?1U:0U)|(b>=20-1e-9?2U:0U);
    *out=(Class)mask;return true;
}
int main(void)
{
    const double amplitudes[4]={0,10,20,50};unsigned cases=0;double x[N];Class out=NONE;
    for(size_t a=0;a<4;++a)for(size_t b=0;b<4;++b)for(unsigned phase=0;phase<8;++phase)for(unsigned dc=0;dc<3;++dc){
        for(size_t n=0;n<N;++n){double t=2*acos(-1.0)*(double)n/N;x[n]=100.0*dc+amplitudes[a]*cos(4*t+0.2*phase)+amplitudes[b]*sin(8*t+0.3*phase);}
        unsigned expected=(amplitudes[a]>=20?1U:0U)|(amplitudes[b]>=20?2U:0U);assert(classify(x,&out));assert((unsigned)out==expected);++cases;
    }
    assert(out==MIXED);x[0]=NAN;assert(!classify(x,&out)&&out==MIXED);x[0]=4096;assert(!classify(x,&out)&&out==MIXED);
    printf("%u amplitude/phase/DC combinations; invalid rollback: PASS\n",cases);return 0;
}
