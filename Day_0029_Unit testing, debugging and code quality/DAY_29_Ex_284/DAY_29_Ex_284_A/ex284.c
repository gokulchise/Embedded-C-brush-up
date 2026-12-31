/* Exercise 284: Fail-closed actuator command interlock */
#include "fault.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    assert(permit(true,true,true,true,0));
    for(unsigned i=0;
    i<32;
    i++){bool p=permit((i&1U)!=0,(i&2U)!=0,(i&4U)!=0,(i&8U)!=0,(i&16U)?1U:0U);
    assert(p==(i==15U));
    }puts("32 interlock combinations: PASS");
    
    return 0;
}
