/* Exercise 288: Checked ADC-to-temperature conversion */
#include "node.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    int32_t v=0;
    assert(convert(0,&v)&&v==-400);
    assert(convert(4095,&v)&&v==1250);
    assert(convert(2048,&v)&&v==425);
    assert(!convert(4096,&v)&&v==425);
    puts("ADC endpoints, midpoint and invalid raw: PASS");
    
    return 0;
}
