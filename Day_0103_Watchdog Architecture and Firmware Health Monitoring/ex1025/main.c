#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for(unsigned hist=0;hist<729;++hist)
    {
        unsigned x=hist; Inhibit s={0}; bool active=false,latched=false;
        for(unsigned j=0;j<6;++j)
        {
            unsigned op=x%3; x/=3;
            if(op<2){active=op==1; if(active)latched=true; update(&s,active);}
            else {assert(acknowledge(&s)==!active); if(!active)latched=false;}
            assert(s.active==active&&s.latched==latched&&permitted(&s)==!latched);
        }
    }
    puts("729 inhibit histories; 4374 state checks: PASS");
    return 0;
}
