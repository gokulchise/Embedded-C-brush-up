#include "module.h"
#include <string.h>
#include <stdio.h>

Result service(Keep *k,uint32_t now)
{
    if(k->failed)return RECONNECT;
    if(k->waiting){if(now-k->ping>=4U){k->failed=true;return RECONNECT;}return WAIT;}
    return now-k->tx>=10U?PING:WAIT;
}
void sent(Keep *k,uint32_t now,bool ping)
{
    k->tx=now;if(ping&&!k->waiting){k->ping=now;k->waiting=true;}
}
void response(Keep *k){k->waiting=false;}
