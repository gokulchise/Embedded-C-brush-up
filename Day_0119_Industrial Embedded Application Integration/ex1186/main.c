#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned h=0;h<262144;++h) {
        Tank t={0}; unsigned code=h,mode=0,level=0; bool pump=false,valid=false; uint32_t stamp=0,now=UINT32_MAX-3U;
        for(unsigned j=0;j<6;++j) { unsigned op=code%8; code/=8; now+=op==7?5U:1U;
            bool fresh_ref=valid&&now-stamp<5U;
            if(op<3) { unsigned v=op==0?500:op==1?2000:3500; assert(observe(&t,now,true,(uint16_t)v,false));
                if(mode==1&&!fresh_ref) mode=2;
                level=v; stamp=now; valid=true;
                pump=mode==1&&(v<=1000||(v<3000&&pump));
            } else if(op==3) { assert(!observe(&t,now,true,0,true)); mode=2; pump=false; valid=false; }
            else if(op==4) { bool ok=mode==0&&fresh_ref; assert(start(&t,now)==ok); if(ok){mode=1; pump=level<=1000;} }
            else if(op==5) { stop(&t); if(mode!=2)mode=0; pump=false; }
            else if(op==6) { bool ok=mode==2&&fresh_ref; assert(reset(&t,now)==ok); if(ok){mode=0;pump=false;} }
            else { service(&t,now); if(mode==1&&!fresh_ref){mode=2;pump=false;} }
            assert((unsigned)t.state==mode&&t.pump==pump&&t.valid==valid&&t.level==level&&t.stamp==stamp);
        }
    } puts("262144 histories; 1572864 tank state checks: PASS");
    return 0;
}
