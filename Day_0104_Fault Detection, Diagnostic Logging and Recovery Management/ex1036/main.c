#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    /* Independent reference uses a shifting linear log and separate bools. */
    for(unsigned h=0;h<262144;++h)
    {
        unsigned x=h;Supervisor s={0};bool active[N]={0},locked=false,first=false;
        unsigned count[N]={0},len=0,lost=0;Event ref[CAP],first_event={0};
        for(unsigned k=0;k<6;++k)
        {
            unsigned op=x%8;x/=8;
            if(op<6)
            {
                unsigned id=op/2;bool on=(op%2)!=0;
                if(on&&!active[id])
                {Event e={id,k};++count[id];if(!first){first=true;first_event=e;}
                 if(len==CAP){for(unsigned j=1;j<CAP;++j)ref[j-1]=ref[j];--len;++lost;}
                 ref[len++]=e;}
                active[id]=on;if(id==2&&on)locked=true;
                assert(input(&s,id,on,k));
            }
            else
            {bool ok=op==7&&!active[0]&&!active[1]&&!active[2];assert(authorize_reset(&s,op==7)==ok);if(ok){locked=false;first=false;}}
            unsigned bits=0;
            for(unsigned j=0;j<N;++j){if(active[j])bits|=1U<<j;assert(s.count[j]==count[j]);}
            assert(s.active==bits&&s.locked==locked&&permitted(&s)==!locked);
            assert(s.first_valid==first&&s.n==len&&s.lost==lost);
            if(first)assert(s.first.id==first_event.id&&s.first.tick==first_event.tick);
            for(unsigned j=0;j<len;++j){Event e;assert(log_read(&s,j,&e)&&e.id==ref[j].id&&e.tick==ref[j].tick);}
        }
    }
    Supervisor s={0};for(unsigned k=0;k<300;++k){assert(input(&s,2,true,k));assert(input(&s,2,false,k));}
    assert(s.count[2]==255&&s.lost==296&&!permitted(&s));assert(!input(&s,3,true,0));
    assert(authorize_reset(&s,true)&&permitted(&s)&&s.count[2]==255);
    puts("262144 fault histories; 1572864 state checks; saturation: PASS");
    return 0;
}
