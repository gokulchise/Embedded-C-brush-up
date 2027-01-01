#include "module.h"
#include <string.h>
bool read_regs(const uint16_t map[8],unsigned addr,unsigned qty,uint16_t *out)
{
    if(!map||!out||addr>=8||!qty||qty>8-addr)return false;
    memmove(out,map+addr,qty*sizeof(*out));
    return true;
}
