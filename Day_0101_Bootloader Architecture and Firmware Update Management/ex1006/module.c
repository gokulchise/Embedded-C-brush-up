#include "module.h"
#include <string.h>

uint16_t crc16(uint16_t c,const uint8_t *a,size_t n)
{
    for(size_t i=0;i<n;++i){
        c=(uint16_t)(c ^ ((uint32_t)a[i]<<8));
        for(unsigned b=0;b<8;++b)c=(uint16_t)(((uint32_t)c<<1)^((c&0x8000U)?0x1021U:0U));
    }
    return c;
}
bool start(Update *u,size_t n,uint16_t c)
{
    if(!u || !n || n>CAP || u->state==RECEIVING) return false;
    *u=(Update){.length=n,.expected=c,.state=RECEIVING}; return true;
}
bool write_chunk(Update *u,size_t offset,const uint8_t *a,size_t n)
{
    if(!u || u->state!=RECEIVING || !a || !n || offset!=u->used || n>u->length-u->used) return false;
    memcpy(u->data+offset,a,n); u->used+=n; return true;
}
bool finish(Update *u)
{
    if(!u || u->state!=RECEIVING || u->used!=u->length) return false;
    u->state=crc16(0xffff,u->data,u->length)==u->expected?READY:FAILED;
    return u->state==READY;
}
void abort_update(Update *u){if(u && u->state==RECEIVING)u->state=FAILED;}
