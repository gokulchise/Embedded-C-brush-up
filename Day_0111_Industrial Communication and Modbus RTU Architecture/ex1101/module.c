#include "module.h"
#include <string.h>
unsigned write_reg(uint16_t map[4],unsigned addr,uint16_t value)
{
    if(!map||addr>=4)return 2;
    map[addr]=value;
    return 0;
}
