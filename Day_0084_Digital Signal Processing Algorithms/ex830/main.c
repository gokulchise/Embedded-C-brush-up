#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

typedef struct {double prev_x,prev_y;} Filter;
static double step(Filter *f,double x)
{
    double y=0.8*(f->prev_y+x-f->prev_x);f->prev_x=x;f->prev_y=y;return y;
}
int main(void)
{
    Filter f={0};double y=0;
    for(unsigned i=0;i<100;++i){y=step(&f,10);assert(fabs(y-10*pow(0.8,(double)i+1))<1e-12);}
    assert(fabs(y)<1e-7);puts("100 high-pass step samples; DC decay: PASS");return 0;
}
