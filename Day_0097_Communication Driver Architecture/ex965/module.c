#include "module.h"
#include <string.h>
#include <limits.h>

bool choose(Arb *a,unsigned mask,unsigned *out)
{
    if(!a||!out||a->next>=4||mask>15)return false;
    for(unsigned k=0;k<4;++k){unsigned c=(a->next+k)%4;if(mask&(1U<<c)){a->next=(c+1)%4;*out=c;return true;}}
    return false;
}
