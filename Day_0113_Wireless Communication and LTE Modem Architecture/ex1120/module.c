#include "module.h"
#include <string.h>
#include <stdio.h>

bool registration(const char *s, bool *registered)
{
    if (!s || !registered || strncmp(s,"+CEREG: ",8)) return false;
    s+=8;
    if (*s<'0' || *s>'5' || s[1]) return false;
    *registered=*s=='1'||*s=='5'; return true;
}
