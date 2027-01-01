#include "module.h"
#include <string.h>
static _Thread_local unsigned status;
void set_status(unsigned v)
{
    status=v;
}
unsigned get_status(void)
{
    return status;
}
