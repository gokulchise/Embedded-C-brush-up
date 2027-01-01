#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    unsigned checks=0;
    for(unsigned id=0;id<4096;id++)for(unsigned len=0;len<16;len++)
    {
        Frame f=
        {
            .id=(uint16_t)id,.len=(uint8_t)len
        } ;
        assert(valid(f)==(id<=2047&&len<=8));
        checks++;
    }
    printf("%u frame combinations: PASS\n",checks);
    return 0;
}
