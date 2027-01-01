#include "module.h"
#include <string.h>

int recover(const Meta m[2])
{
    if(!m[0].valid)return m[1].valid?1:-1;
    if(!m[1].valid)return 0;
    uint16_t d=(uint16_t)(m[0].gen-m[1].gen);
    if(!d)return m[0].slot==m[1].slot?0:-2;
    if(d==32768U)return -2;
    return d<32768U?0:1;
}
