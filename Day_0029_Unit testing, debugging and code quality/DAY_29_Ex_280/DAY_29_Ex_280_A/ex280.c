/* Exercise 280: First-fault freeze-frame diagnostic capture */
#include "fault.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    Freeze f={0};
    capture(&f,10,0,100);
    assert(!f.valid);
    capture(&f,20,1,850);
    capture(&f,30,2,900);
    assert(f.valid && f.time==20 && f.mask==1 && f.reading==850);
    puts("First fault: t=20, reading=850; preserved: PASS");
    
    return 0;
}
