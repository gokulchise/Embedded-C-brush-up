#include "module.h"
#include <string.h>
#include <stdio.h>

bool build(const char *apn, char *out, size_t cap)
{
    if (!apn || !out) return false;
    size_t n=0;
    for (;apn[n];++n) {
        unsigned char ch=(unsigned char)apn[n];
        if(n==63 || !((ch>='a'&&ch<='z')||(ch>='A'&&ch<='Z')||(ch>='0'&&ch<='9')||ch=='.'||ch=='-')) return false;
    }
    if (!n) return false;
    char tmp[96]; int k=snprintf(tmp,sizeof tmp,"AT+CGDCONT=1,\"IP\",\"%s\"\r",apn);
    if(k<0 || (size_t)k>=sizeof tmp || (size_t)k>=cap) return false;
    memcpy(out,tmp,(size_t)k+1U); return true;
}
