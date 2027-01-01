#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

static int64_t dot(const int16_t a[3],const int16_t b[3])
{
    int64_t s=0; for(size_t i=0;i<3;++i) s+=(int64_t)a[i]*b[i]; return s;
}
static double norm(const int16_t a[3]) {return sqrt((double)dot(a,a));}
int main(void)
{
    const int16_t a[3]={3,4,12},b[3]={4,-3,0},c[3]={INT16_MIN,INT16_MIN,INT16_MIN};
    assert(dot(a,b)==0 && norm(a)==13.0);
    assert(dot(c,c)==INT64_C(3221225472));
    puts("Dot=0, magnitude=13; signed limits: PASS"); return 0;
}
