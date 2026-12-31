/* Exercise 278: Asymmetric sample-based fault qualification */
#include "fault.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    Qual q={0};
    assert(!qualify(&q,true,3,2));
    assert(!qualify(&q,true,3,2));
    assert(qualify(&q,true,3,2));
    assert(qualify(&q,false,3,2));
    assert(!qualify(&q,false,3,2));
    puts("3 bad samples trip; 2 good samples clear: PASS");
    
    return 0;
}
