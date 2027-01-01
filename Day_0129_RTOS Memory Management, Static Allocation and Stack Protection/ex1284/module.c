#include "module.h"
#include <string.h>
bool layout(size_t count,size_t stack,size_t overhead,size_t cap,size_t *out)
{
    if(!out||!count||!stack||overhead>cap||count>(cap-overhead)/stack)return false;
    *out=count*stack+overhead;
    return true;
}
