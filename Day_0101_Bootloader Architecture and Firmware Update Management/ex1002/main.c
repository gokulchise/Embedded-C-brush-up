#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for(unsigned v=0;v<256;++v){Stage s={0};uint8_t a[]={(uint8_t)v,1,2};
        assert(chunk(&s,0,a,3)==NEW);assert(chunk(&s,0,a,3)==REPLAY);
        a[0]^=1;assert(chunk(&s,0,a,3)==INVALID);assert(s.used==3 && s.data[0]==v);
        assert(chunk(&s,2,a,3)==INVALID);assert(chunk(&s,4,a,1)==INVALID);
    }
    puts("256 replay/conflict scenarios: PASS");
    return 0;
}
