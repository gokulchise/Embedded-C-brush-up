#ifndef RECORD_H
#define RECORD_H
#include "flash.h"
#define REC_SIZE 12U
#define MARK_INDEX 11U
#define COMMITTED UINT8_C(0xA5)
typedef struct { uint32_t generation; uint16_t interval; uint8_t enabled; } Record;
static inline uint16_t crc16(const uint8_t *p, size_t n)
{
    uint32_t c = 0xFFFFU;
    for(size_t i=0; i<n; ++i) {
        c ^= (uint32_t)p[i] << 8U;
        for(unsigned b=0; b<8U; ++b)
            c = ((c << 1U) ^ ((c & 0x8000U) ? 0x1021U : 0U)) & 0xFFFFU;
    }
    return (uint16_t)c;
}
static inline bool valid_config(Record r)
{
    return r.interval >= 10U && r.interval <= 10000U && r.enabled <= 1U;
}
/* Byte layout: magic, version, generation BE32, interval BE16, enabled, CRC BE16, marker. */
static inline bool encode(Record r, uint8_t out[REC_SIZE])
{
    if (!valid_config(r)) return false;
    out[0]=0xC7U; out[1]=1U;
    for(unsigned i=0;i<4U;++i) out[2U+i]=(uint8_t)(r.generation >> (24U-8U*i));
    out[6]=(uint8_t)(r.interval>>8U); out[7]=(uint8_t)r.interval; out[8]=r.enabled;
    uint16_t c=crc16(out,9U); out[9]=(uint8_t)(c>>8U); out[10]=(uint8_t)c;
    out[11]=COMMITTED; return true;
}
static inline bool decode(const uint8_t *p, size_t n, Record *out)
{
    if(n!=REC_SIZE || p[0]!=0xC7U || p[1]!=1U || p[11]!=COMMITTED) return false;
    if(crc16(p,9U)!=((uint32_t)p[9]<<8U | p[10])) return false;
    Record r={0};
    for(unsigned i=0;i<4U;++i) r.generation=(r.generation<<8U)|p[2U+i];
    r.interval=(uint16_t)((uint32_t)p[6]<<8U | p[7]); r.enabled=p[8];
    if(!valid_config(r)) return false;
    *out=r; return true;
}
/* Simulated power cut after budget bytes. Marker is written last. */
static inline bool write_record(Flash *f, size_t block, Record r, size_t budget)
{
    uint8_t p[REC_SIZE];
    if(block>=BLOCKS || !encode(r,p)) return false;
    for(size_t i=0;i<REC_SIZE;++i){
        if(i>=budget || !flash_program(f,block*BLOCK+i,p[i])) return false;
    }
    return true;
}
static inline bool read_record(const Flash *f,size_t block,Record *out)
{
    return block<BLOCKS && decode(f->bytes+block*BLOCK,REC_SIZE,out);
}
typedef enum {OLDER, EQUAL, NEWER, AMBIGUOUS} Order;
static inline Order order(uint32_t a,uint32_t b)
{
    uint32_t d=a-b;
    if(d==0U)return EQUAL;
    if(d==UINT32_C(0x80000000))return AMBIGUOUS;
    return d<UINT32_C(0x80000000)?NEWER:OLDER;
}
/* -1: neither valid; -2: ambiguous or conflicting equal generations. */
static inline int select_latest(const Flash *f,Record *out)
{
    Record a,b; bool va=read_record(f,0,&a),vb=read_record(f,1,&b);
    if(!va&&!vb)return -1;
    if(va&&!vb){*out=a;return 0;} if(vb&&!va){*out=b;return 1;}
    Order o=order(a.generation,b.generation);
    if(o==AMBIGUOUS || (o==EQUAL && (a.interval!=b.interval || a.enabled!=b.enabled)))return -2;
    if(o==OLDER){*out=b;return 1;} *out=a;return 0;
}
/* Caller supplies new config; store assigns generation. Erase only inactive slot. */
static inline bool save(Flash *f,Record candidate,size_t budget)
{
    if(!valid_config(candidate))return false;
    Record old; int active=select_latest(f,&old);
    if(active==-2)return false;
    size_t target=active==0?1U:0U;
    candidate.generation=active<0?0U:old.generation+1U;
    return flash_erase(f,target)&&write_record(f,target,candidate,budget);
}
#endif
