#include "module.h"
#include <string.h>
#include <stdio.h>

bool start(Modem *m,uint32_t now)
{
    if(m->state!=OFF && !(m->state==BACKOFF && now-m->stamp>=8U)) return false;
    m->state=SYNC; m->stamp=now; return true;
}
State step(Modem *m,uint32_t now,Event e)
{
    if(m->state==OFF||m->state==BACKOFF) return m->state;
    if(e==FAIL||e==LOST||(m->state!=ONLINE&&now-m->stamp>=10U)){
        m->state=BACKOFF; m->stamp=now;
    } else if(e==SUCCESS && m->state!=ONLINE){
        switch(m->state){
            case SYNC:m->state=SIM;break;
            case SIM:m->state=REGISTER;break;
            case REGISTER:m->state=DATA;break;
            case DATA:m->state=ONLINE;break;
            default:break;
        }
        m->stamp=now;
    }
    return m->state;
}
