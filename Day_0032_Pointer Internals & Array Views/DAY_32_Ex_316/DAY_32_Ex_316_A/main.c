#include "samples.h"
#include "check.h"
#include <stdint.h>
int main(void)
{
    uint16_t data[]={100,1000,200,2000,300,3000};
    SampleView v={data,6,3,2};uint16_t a=0,b=0;
    CHECK(Sample_Average(v,0,&a)&&a==200);
    CHECK(Sample_Average(v,1,&b)&&b==2000);
    printf("Channel 0=%u; Channel 1=%u\n",(unsigned)a,(unsigned)b);
    CHECK(!Sample_Average(v,2,&a)&&a==200);
    SampleView bad=v;bad.frames=SIZE_MAX;CHECK(!Sample_Average(bad,0,&a)&&a==200);
    bad=v;bad.capacity=5;CHECK(!Sample_Average(bad,0,&a));
    bad=v;bad.channels=0;CHECK(!Sample_Average(bad,0,&a));
    CHECK(!Sample_Average(v,0,NULL));
    uint16_t two[4]={0};SampleView small={two,4,2,2};unsigned checks=0;
    for(unsigned ch=0;ch<2U;++ch) for(unsigned x=0;x<32U;++x) for(unsigned y=0;y<32U;++y){
        two[ch]=(uint16_t)x;two[2U+ch]=(uint16_t)y;
        CHECK(Sample_Average(small,ch,&a)&&a==(x+y+1U)/2U);++checks;
    }
    two[0]=UINT16_MAX;two[2]=UINT16_MAX;
    CHECK(Sample_Average(small,0,&a)&&a==UINT16_MAX);
    printf("%u exhaustive two-sample channel checks: PASS\n",checks);
    return 0;
}
