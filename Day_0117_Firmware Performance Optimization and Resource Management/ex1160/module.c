#include "module.h"
#include <string.h>

bool reserve(size_t *used,size_t n,size_t align,size_t *offset)
{
    if(!used || !offset || used==offset || *used>64 || !n || !align || align>64 || (align&(align-1))) return false;
    size_t pad=(align-*used%align)%align;
    if(pad>64-*used || n>64-*used-pad) return false;
    *offset=*used+pad; *used=*offset+n; return true;
}
