#ifndef DIAG_H
#define DIAG_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
static inline void inc(uint32_t *p){if(*p<UINT32_MAX)++*p;}
static inline uint32_t snapshot(uint32_t *flags,uint32_t mask){uint32_t seen=*flags&mask;*flags&=~seen;return seen;}
static inline bool frame(uint32_t sp,uint32_t low,uint32_t high){return low<=high&&sp>=low&&sp<=high&&sp%8U==0&&high-sp>=32;}
static inline void put(uint8_t *p,uint32_t v){p[0]=(uint8_t)(v>>24);p[1]=(uint8_t)(v>>16);p[2]=(uint8_t)(v>>8);p[3]=(uint8_t)v;}
static inline uint32_t get(const uint8_t *p){return ((uint32_t)p[0]<<24)|((uint32_t)p[1]<<16)|((uint32_t)p[2]<<8)|p[3];}
static inline uint8_t crc(const uint8_t *p,size_t n){uint8_t c=0;while(n--){c^=*p++;for(unsigned k=0;k<8;++k)c=(uint8_t)(((uint32_t)c<<1)^((c&128U)?7U:0U));}return c;}
typedef struct {uint32_t pc,cause;} Crash;
static inline void encode(uint8_t p[10],Crash c){p[0]=1;put(p+1,c.pc);put(p+5,c.cause);p[9]=crc(p,9);}
static inline bool decode(const uint8_t *p,size_t n,Crash *out){if(!p||!out||n!=10||p[0]!=1||crc(p,9)!=p[9])return false;*out=(Crash){get(p+1),get(p+5)};return true;}
typedef struct {bool valid;uint32_t first_time,first_cause,count;} Fault;
static inline void fault(Fault *f,uint32_t t,uint32_t cause){if(!f->valid){f->valid=true;f->first_time=t;f->first_cause=cause;}inc(&f->count);}
typedef struct {uint32_t a[4],lost;unsigned head,n;} Trace;
static inline void trace(Trace *r,uint32_t v){if(r->n==4){r->head=(r->head+1U)%4U;--r->n;inc(&r->lost);}r->a[(r->head+r->n)%4U]=v;++r->n;}
typedef struct {bool valid;uint32_t last,suppressed;} Limit;
static inline bool allow(Limit *l,uint32_t now){if(l->valid&&(uint32_t)(now-l->last)<100U){inc(&l->suppressed);return false;}l->valid=true;l->last=now;return true;}
typedef enum {WAIT,FEED,EXPIRED,MISSING} Decision;
static inline Decision window(uint32_t elapsed,bool healthy){if(elapsed>=100U)return EXPIRED;if(elapsed<40U)return WAIT;return healthy?FEED:MISSING;}
typedef struct {uint32_t epoch,votes;} Health;
static inline bool vote(Health *h,uint32_t epoch,uint32_t bits){if(epoch!=h->epoch||!bits||(bits&~UINT32_C(7)))return false;h->votes|=bits;return true;}
static inline bool advance(Health *h){if(h->epoch==UINT32_MAX)return false;++h->epoch;h->votes=0;return true;}
typedef struct {uint32_t streak;bool degraded;} Reset;
static inline void reset_event(Reset *r,bool watchdog){if(watchdog)inc(&r->streak);else r->streak=0;if(r->streak>=3)r->degraded=true;}
static inline bool recover(Reset *r,bool stable,bool requested){if(!stable||!requested)return false;*r=(Reset){0};return true;}
#endif
