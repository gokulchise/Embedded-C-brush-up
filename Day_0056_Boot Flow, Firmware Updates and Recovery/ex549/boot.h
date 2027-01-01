#ifndef BOOT_H
#define BOOT_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
static inline bool extent(uint32_t base,uint32_t cap,uint32_t addr,uint32_t n){return n>0 && addr>=base && addr-base<cap && n<=cap-(addr-base) && n-1U<=UINT32_MAX-addr;}
static inline bool vectors(uint32_t sp,uint32_t pc,uint32_t base,uint32_t len){return sp>0x20000000U && sp<=0x20020000U && sp%8U==0 && (pc&1U) && extent(base,len,pc&~UINT32_C(1),2);}
static inline uint32_t be32(const uint8_t *p){return ((uint32_t)p[0]<<24)|((uint32_t)p[1]<<16)|((uint32_t)p[2]<<8)|p[3];}
static inline void put32(uint8_t *p,uint32_t v){p[0]=(uint8_t)(v>>24);p[1]=(uint8_t)(v>>16);p[2]=(uint8_t)(v>>8);p[3]=(uint8_t)v;}
typedef struct {uint32_t board,version,length;} Manifest;
static inline bool manifest(const uint8_t *p,size_t n,Manifest *out){if(!p||!out||n!=16||memcmp(p,"FW01",4)!=0)return false; Manifest m={be32(p+4),be32(p+8),be32(p+12)};if(!m.length||m.length>4096)return false;*out=m;return true;}
static inline bool admit(Manifest m,uint32_t board,uint32_t floor){return m.board==board && m.version>=floor && m.length>0 && m.length<=4096;}
typedef struct {uint8_t data[16];size_t total,used;bool verified;} Assembly;
static inline bool append(Assembly *a,size_t off,const uint8_t *p,size_t n){if(!a||!p||!n||a->total>sizeof a->data||a->used>a->total||off!=a->used||n>a->total-a->used)return false;memmove(a->data+off,p,n);a->used+=n;a->verified=false;return true;}
static inline bool eligible(const Assembly *a){return a->total>0 && a->total<=sizeof a->data && a->used==a->total && a->verified;}
typedef struct {bool valid,confirmed;uint32_t version;unsigned attempts;} Slot;
typedef struct {Slot slot[2];int running;} Boot;
static inline int choose(const Boot *b){int best=-1;for(int i=0;i<2;++i){const Slot *s=&b->slot[i];if(!s->valid||(!s->confirmed&&!s->attempts))continue;if(best<0||s->version>b->slot[best].version)best=i;}return best;}
static inline int launch(Boot *b){if(b->running!=-1)return -1;int i=choose(b);if(i>=0){if(!b->slot[i].confirmed)--b->slot[i].attempts;b->running=i;}return i;}
static inline bool confirm(Boot *b,int slot,uint32_t version){if(slot<0||slot>=2||slot!=b->running||!b->slot[slot].valid||b->slot[slot].version!=version)return false;b->slot[slot].confirmed=true;return true;}
#endif
