#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

typedef struct {double m[9];double bias[3];} Calibration;
static bool transform(const Calibration *c,const int16_t raw[3],double out[3])
{
    if(!c||!raw||!out)return false;
    for(size_t i=0;i<9;++i)if(!isfinite(c->m[i])||fabs(c->m[i])>10)return false;
    for(size_t i=0;i<3;++i)if(!isfinite(c->bias[i])||fabs(c->bias[i])>1000||raw[i]<-4096||raw[i]>4095)return false;
    double tmp[3];
    for(size_t r=0;r<3;++r){double s=c->bias[r];for(size_t k=0;k<3;++k)s+=c->m[r*3+k]*(double)raw[k];tmp[r]=s;}
    memcpy(out,tmp,sizeof tmp);return true;
}
int main(void)
{
    Calibration c={{0,-0.5,0,0.5,0,0,0,0,2},{10,-20,5}};unsigned cases=0;
    for(int x=-4;x<=4;++x)for(int y=-4;y<=4;++y)for(int z=-4;z<=4;++z){
        int16_t raw[3]={(int16_t)x,(int16_t)y,(int16_t)z};double out[3];assert(transform(&c,raw,out));
        assert(out[0]==10-0.5*y&&out[1]==-20+0.5*x&&out[2]==5+2*z);++cases;
    }
    int16_t raw[3]={100,200,300};double out[3];assert(transform(&c,raw,out));printf("Calibrated: %.1f %.1f %.1f\n",out[0],out[1],out[2]);
    c.m[0]=NAN;assert(!transform(&c,raw,out));assert(out[0]==-90&&out[1]==30&&out[2]==605);c.m[0]=0;raw[0]=4096;assert(!transform(&c,raw,out));assert(out[0]==-90&&out[1]==30&&out[2]==605);
    printf("%u vector transforms; invalid input rollback: PASS\n",cases);return 0;
}
