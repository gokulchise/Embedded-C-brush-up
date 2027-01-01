#include "module.h"

bool erase_range(size_t offset,size_t n)
{
    return n && offset<64 && offset%16==0 && n%16==0 && n<=64-offset;
}
