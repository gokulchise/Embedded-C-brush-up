#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

typedef struct {double h[3];} Fir;
static double step(Fir *f,double x)
{
    f->h[2]=f->h[1];f->h[1]=f->h[0];f->h[0]=x;
    return 0.25*f->h[0]+0.5*f->h[1]+0.25*f->h[2];
}
int main(void)
{
    Fir f={0};const double expected[5]={0.25,0.5,0.25,0,0};
    for(size_t i=0;i<5;++i)assert(step(&f,i==0?1:0)==expected[i]);
    for(size_t i=0;i<10;++i){double y=step(&f,4);if(i>=2)assert(y==4);}
    puts("Impulse 0.25 0.50 0.25; step response: PASS");return 0;
}
