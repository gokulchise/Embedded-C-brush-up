#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

static bool solve(const double a[9],const double b[3],double out[3])
{
    if(!a||!b||!out) return false;
    double m[3][4];
    for(size_t i=0;i<3;++i){
        for(size_t j=0;j<4;++j){double v=j==3?b[i]:a[i*3+j]; if(!isfinite(v)||fabs(v)>1000) return false; m[i][j]=v;}
    }
    for(size_t k=0;k<3;++k){
        size_t p=k;
        for(size_t i=k+1;i<3;++i) if(fabs(m[i][k])>fabs(m[p][k])) p=i;
        if(fabs(m[p][k])<1e-10) return false;
        for(size_t j=k;j<4;++j){double v=m[k][j];m[k][j]=m[p][j];m[p][j]=v;}
        for(size_t i=k+1;i<3;++i){double f=m[i][k]/m[k][k]; for(size_t j=k;j<4;++j)m[i][j]-=f*m[k][j];}
    }
    double x[3]={0};
    for(size_t i=3;i-->0;){double s=m[i][3]; for(size_t j=i+1;j<3;++j)s-=m[i][j]*x[j];x[i]=s/m[i][i];if(!isfinite(x[i]))return false;}
    memcpy(out,x,sizeof x); return true;
}
int main(void)
{
    const double a[9]={0,2,1,1,-1,1,2,1,0}; unsigned cases=0;
    for(int x=-3;x<=3;++x)for(int y=-3;y<=3;++y)for(int z=-3;z<=3;++z){
        double b[3]={2.0*y+z,x-y+z,2.0*x+y},o[3];assert(solve(a,b,o));
        assert(fabs(o[0]-x)<1e-9&&fabs(o[1]-y)<1e-9&&fabs(o[2]-z)<1e-9);++cases;
    }
    double zero[9]={0},b[3]={1,2,3},out[3]={9,8,7}; assert(!solve(zero,b,out)); assert(out[0]==9&&out[1]==8&&out[2]==7);
    printf("%u pivoted systems; singular rollback: PASS\n",cases);return 0;
}
