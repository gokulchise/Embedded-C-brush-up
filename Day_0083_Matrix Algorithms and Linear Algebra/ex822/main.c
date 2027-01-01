#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

static bool solve(const int16_t a[4],const int16_t b[2],double out[2])
{
    if(!a||!b||!out) return false;
    int64_t d=(int64_t)a[0]*a[3]-(int64_t)a[1]*a[2];
    if(!d) return false;
    double x=(double)((int64_t)b[0]*a[3]-(int64_t)a[1]*b[1])/(double)d;
    double y=(double)((int64_t)a[0]*b[1]-(int64_t)b[0]*a[2])/(double)d;
    out[0]=x; out[1]=y; return true;
}
int main(void)
{
    const int16_t a[4]={2,1,1,-1},b[2]={7,2},s[4]={1,2,2,4}; double out[2]={0};
    assert(solve(a,b,out)); assert(fabs(out[0]-3)<1e-12 && fabs(out[1]-1)<1e-12);
    assert(!solve(s,b,out)); assert(out[0]==3 && out[1]==1);
    puts("x=3 y=1; singular rollback: PASS"); return 0;
}
