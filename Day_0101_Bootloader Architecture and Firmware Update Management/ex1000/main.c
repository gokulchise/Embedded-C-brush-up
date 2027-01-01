#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for (uint32_t v=0;v<16;++v) for (uint32_t c=0;c<16;++c)
        for (uint32_t f=0;f<16;++f) {
            assert((admit(7,v,c,f)==ADMIT)==(v>=f && v>c));
            assert(admit(8,v,c,f)==WRONG_BOARD);
        }
    puts("4096 version combinations and wrong-board checks: PASS");
    return 0;
}
