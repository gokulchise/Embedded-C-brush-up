#include "module.h"

uint16_t crc16(const uint8_t *a, size_t n)
{
    uint16_t c=0xFFFFU;
    for (size_t i=0;i<n;++i) {
        c=(uint16_t)(c ^ ((uint32_t)a[i]<<8));
        for (unsigned j=0;j<8;++j)
            c=(uint16_t)(((uint32_t)c<<1)^((c&0x8000U)?0x1021U:0U));
    }
    return c;
}
void encode(Record r,uint8_t a[SLOT])
{
    a[0]=(uint8_t)(r.gen>>8); a[1]=(uint8_t)r.gen;
    a[2]=(uint8_t)(r.value>>8); a[3]=(uint8_t)r.value;
    uint16_t c=crc16(a,4); a[4]=(uint8_t)(c>>8); a[5]=(uint8_t)c; a[6]=0xA5;
}
bool decode(const uint8_t a[SLOT],Record *out)
{
    if (!out || a[6]!=0xA5 || crc16(a,4)!=(uint16_t)(((unsigned)a[4]<<8)|a[5])) return false;
    *out=(Record){(uint16_t)(((unsigned)a[0]<<8)|a[1]),(uint16_t)(((unsigned)a[2]<<8)|a[3])};
    return true;
}
int select_slot(const uint8_t a[SLOT],const uint8_t b[SLOT],Record *out)
{
    Record x={0},y={0}; bool ax=decode(a,&x),by=decode(b,&y);
    if (!out || (!ax && !by)) return -1;
    int i;
    if (!ax) i=1;
    else if (!by) i=0;
    else {
        uint16_t d=(uint16_t)(y.gen-x.gen);
        if (d==32768U || (!d && x.value!=y.value)) return -2;
        i=(d && d<32768U)?1:0;
    }
    *out=i?y:x; return i;
}
int scan(uint8_t a[4][SLOT],Record *out)
{
    int last=-1; Record t;
    if (!out) return -1;
    for (int i=0;i<4;++i) if (decode(a[i],&t)) { last=i; *out=t; }
    return last;
}
