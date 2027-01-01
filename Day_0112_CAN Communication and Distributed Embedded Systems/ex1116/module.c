#include "module.h"
#include <string.h>
bool receive(Service *s,Frame f,uint32_t now)
{
    if(!s||f.id<0x180||f.id>0x182||f.len!=3||f.data[1]>15)return false;
    Node *n=&s->nodes[f.id-0x180U];
    unsigned d=(uint8_t)(f.data[0]-n->seq);
    if(n->seen&&now-n->stamp<10U&&(!d||d>=128))return false;
    *n=(Node)
    {
        true,f.data[0],(uint16_t)(((unsigned)f.data[1]<<8)|f.data[2]),now
    } ;
    return true;
}
bool latest(const Service *s,unsigned id,uint32_t now,uint16_t *out)
{
    if(!s||!out||id>=3)return false;
    const Node *n=&s->nodes[id];
    if(!n->seen||now-n->stamp>=10U)return false;
    *out=n->raw;
    return true;
}
