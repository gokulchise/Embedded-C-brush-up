#include "module.h"
#include <string.h>
#include <stdio.h>

static bool number(const char **p, unsigned *out)
{
    unsigned v=0, n=0;
    while (**p>='0' && **p<='9') {
        if (++n>2) return false;
        v=v*10U+(unsigned)(*(*p)++-'0');
    }
    if (!n) return false;
    *out=v; return true;
}
bool csq(const char *s, unsigned *rssi, unsigned *ber)
{
    if (!s || !rssi || !ber || rssi==ber || strncmp(s,"+CSQ: ",6)) return false;
    s+=6; unsigned a,b;
    if (!number(&s,&a) || *s++!=',' || !number(&s,&b) || *s) return false;
    if ((a>31 && a!=99) || (b>7 && b!=99)) return false;
    *rssi=a; *ber=b; return true;
}
