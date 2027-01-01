#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main(void){
    const uint16_t values[]={1000,3000,4000,4096};
    for(unsigned h=0;h<4096;++h){
        Service s={0};assert(init(&s,(Config){800,10,1800,2500}));
        uint16_t a[6]={0};unsigned n=0,code=h;bool alarm=false;
        for(unsigned i=0;i<6;++i){uint16_t x=values[code%4];code/=4;Reading old=s.latest;unsigned prev=s.n,next=s.next;
            if(x>4095){assert(!feed(&s,x));assert(s.n==prev&&s.next==next&&s.latest.raw==old.raw&&s.latest.mv==old.mv&&s.latest.filtered==old.filtered&&s.latest.alarm==old.alarm);continue;}
            assert(feed(&s,x));uint16_t v=(uint16_t)lround(x*0.8+10);a[n++]=v;uint16_t f=v;
            if(n>=3){uint16_t b[3]={a[n-3],a[n-2],a[n-1]};for(unsigned k=0;k<3;++k)for(unsigned j=k+1;j<3;++j)if(b[k]>b[j]){uint16_t t=b[k];b[k]=b[j];b[j]=t;}f=b[1];}
            if(f>=2500)alarm=true;else if(f<=1800)alarm=false;
            Reading r;assert(snapshot(&s,&r)&&r.raw==x&&r.mv==v&&r.filtered==f&&r.alarm==alarm);
        }
    }
    Service s={0};Reading r={.raw=77};assert(!snapshot(&s,&r)&&r.raw==77);assert(!init(&s,(Config){0,0,1,2}));assert(init(&s,(Config){800,-100,1,2}));assert(!feed(&s,0)&&!s.valid);
    puts("4096 histories; 24576 input steps; calibration/filter/alarm rollback: PASS");
}
