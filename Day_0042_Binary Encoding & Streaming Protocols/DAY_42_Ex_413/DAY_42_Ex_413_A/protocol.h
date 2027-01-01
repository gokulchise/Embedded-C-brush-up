#ifndef PROTOCOL_H
#define PROTOCOL_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
/* bit lengths are explicit; caller supplies valid backing storage. */
typedef struct { const uint8_t *p; size_t bits, pos; } Reader;
typedef struct { uint8_t *p; size_t bits, pos; } Writer;
static inline bool read_bits(Reader *r, unsigned n, uint32_t *out) {
    if (!r || !out || !r->p || n>32 || r->pos>r->bits || n>r->bits-r->pos) return false;
    uint32_t v=0;
    for(unsigned i=0;i<n;++i){size_t k=r->pos+i; v=(v<<1)|((uint32_t)r->p[k/8]>>(7U-(unsigned)(k%8)) & 1U);}
    r->pos+=n; *out=v; return true;
}
static inline bool write_bits(Writer *w,unsigned n,uint32_t v){
    if(!w || !w->p || n>32 || w->pos>w->bits || n>w->bits-w->pos || (n<32 && (v>>n)!=0)) return false;
    for(unsigned i=0;i<n;++i){size_t k=w->pos+i; uint8_t m=(uint8_t)(1U<<(7U-(unsigned)(k%8))); if((v>>(n-1U-i))&1U) w->p[k/8]|=m; else w->p[k/8]&=(uint8_t)~m;}
    w->pos+=n; return true;
}
static inline int32_t signed12(uint32_t v){return v<2048U?(int32_t)v:(int32_t)v-4096;}
static inline bool pack12(int32_t a,int32_t b,uint8_t out[3]){
    if(!out || a< -2048 || a>2047 || b< -2048 || b>2047) return false;
    uint32_t x=(uint32_t)a&4095U,y=(uint32_t)b&4095U;
    out[0]=(uint8_t)(x>>4);out[1]=(uint8_t)((x<<4)|(y>>8));out[2]=(uint8_t)y;return true;
}
static inline bool unpack12(const uint8_t *p,size_t n,int32_t *a,int32_t *b){
    if(!p || n!=3 || !a || !b || a==b) return false;
    *a=signed12(((uint32_t)p[0]<<4)|(p[1]>>4));*b=signed12(((uint32_t)(p[1]&15U)<<8)|p[2]);return true;
}
static inline bool leb(const uint8_t *p,size_t n,uint32_t *out,size_t *used){
    if(!p||!out||!used)return false;
    uint32_t v=0;
    for(size_t i=0;i<n && i<5;++i){uint32_t x=p[i]&127U;if(i==4 && x>15U)return false;v|=x<<(7U*(unsigned)i);if(!(p[i]&128U)){if(i && !x)return false;*out=v;*used=i+1;return true;}}
    return false;
}
static inline uint32_t zig(int32_t v){return v>=0?(uint32_t)v*2U:(uint32_t)(-(int64_t)v)*2U-1U;}
static inline int32_t unzig(uint32_t v){return (v&1U)?(int32_t)(-1-(int64_t)(v>>1)):(int32_t)(v>>1);}
typedef struct { uint32_t sum; uint8_t high; bool odd; } Sum;
static inline void sum_word(Sum *s,uint32_t w){s->sum+=w;s->sum=(s->sum&65535U)+(s->sum>>16);}
static inline void sum_update(Sum *s,const uint8_t *p,size_t n){for(size_t i=0;i<n;++i){if(s->odd){sum_word(s,((uint32_t)s->high<<8)|p[i]);s->odd=false;}else{s->high=p[i];s->odd=true;}}}
static inline uint16_t sum_finish(Sum s){if(s.odd)sum_word(&s,(uint32_t)s.high<<8);return (uint16_t)~s.sum;}
static inline uint8_t crc_step(uint8_t c){for(unsigned i=0;i<8;++i)c=(uint8_t)(((uint32_t)c<<1)^((c&128U)?7U:0U));return c;}
static inline uint8_t crc8(const uint8_t *p,size_t n){uint8_t c=0;for(size_t i=0;i<n;++i)c=crc_step((uint8_t)(c^p[i]));return c;}
static inline bool cobs(const uint8_t *p,size_t n,uint8_t *out,size_t cap,size_t *used){
    uint8_t tmp[256];size_t i=0,k=0;
    if(!p||!n||!out||!used)return false;
    while(i<n){unsigned code=p[i++];if(!code || (size_t)(code-1U)>n-i)return false;
        for(unsigned j=1;j<code;++j){if(!p[i]||k==sizeof tmp)return false;tmp[k++]=p[i++];}
        if(code!=255U && i<n){if(k==sizeof tmp)return false;tmp[k++]=0;}}
    if(k>cap)return false;
    memcpy(out,tmp,k);*used=k;return true;
}
typedef struct { uint8_t data[8];size_t len,used;bool ready; } Collector;
typedef enum { MORE, READY, BAD, BUSY } Feed;
/* Invalid lengths reset the collector. Transport must provide a boundary to recover reliably. */
static inline Feed feed(Collector *c,uint8_t b){if(c->ready)return BUSY;if(!c->len){if(!b||b>sizeof c->data)return BAD;c->len=b;c->used=0;return MORE;}c->data[c->used++]=b;if(c->used==c->len){c->ready=true;return READY;}return MORE;}
static inline void consume(Collector *c){c->len=0;c->used=0;c->ready=false;}
#endif
