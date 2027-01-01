#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned h=0;h<262144U;++h) {
        Controller c={0}; unsigned x=h, mode=0, count=0, raw=0; bool have=false, alarm=false;
        for(unsigned k=0;k<6;++k) {
            unsigned op=x%8U; x/=8U; bool ok=false, expected=false;
            if(op==0) { ok=start(&c); expected=mode==0; if(expected) { mode=1; have=false; alarm=false; } }
            else if(op==1) { stop(&c); if(mode!=2) mode=0; have=false; alarm=false; }
            else if(op==2 || op==3) { ok=reset(&c,op==2); expected=mode==2 && op==2; if(expected) { mode=0; have=false; alarm=false; } }
            else {
                const unsigned values[4]={1000,2750,3500,4096}; unsigned v=values[op-4];
                ok=sample(&c,op!=7,(uint16_t)v); expected=mode==1 && op!=7;
                if(mode==1) { if(op==7) { mode=2; have=false; alarm=false; ++count; } else { raw=v; have=true; alarm=(v>=3000)||(v>2500 && alarm); } }
            }
            assert(ok==expected && (unsigned)c.state==mode && c.valid==have && c.alarm==alarm && c.count==count && c.raw==raw);
            uint8_t a[4]={9,9,9,9}; assert(telemetry(&c,a)==(mode==1 && have));
            if(mode==1 && have) { assert(((unsigned)a[0]<<8|a[1])==raw && a[2]==(unsigned)alarm && (a[0]^a[1]^a[2]^a[3])==0); }
            else assert(a[0]==9&&a[1]==9&&a[2]==9&&a[3]==9);
        }
    }
    Controller c={.state=RUNNING,.count=UINT32_MAX}; assert(!sample(&c,false,0)&&c.count==UINT32_MAX);
    puts("262144 histories; 1572864 controller states and telemetry checks: PASS");
    return 0;
}
