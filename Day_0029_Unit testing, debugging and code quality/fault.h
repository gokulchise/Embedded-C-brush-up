#ifndef FAULT_H
#define FAULT_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>
typedef struct { uint32_t active, latched; } Fault;
static inline void fault_update(Fault *f,uint32_t active){ f->active=active; f->latched|=active; }
static inline void fault_clear(Fault *f,uint32_t mask){ f->latched &= ~(mask & ~f->active); }
typedef struct { unsigned count; bool active; } Qual;
static inline bool qualify(Qual *q,bool bad,unsigned trip,unsigned clear){
    if(!trip || !clear) return q->active;
    if(bad==q->active){q->count=0; return q->active;}
    if(++q->count >= (bad?trip:clear)){q->active=bad; q->count=0;}
    return q->active;
}
/* Priority: bit 2 critical, bit 1 major, bit 0 minor; ties use lower ID. */
static inline int priority(uint32_t mask){
    const unsigned severity[]={1,2,3,3}; int best=-1; unsigned level=0;
    for(unsigned i=0;i<4;i++) if((mask & (UINT32_C(1)<<i)) && severity[i]>level){best=(int)i; level=severity[i];}
    return best;
}
typedef struct { bool valid; uint32_t time, mask; int32_t reading; } Freeze;
static inline void capture(Freeze *f,uint32_t time,uint32_t mask,int32_t reading){ if(!f->valid && mask) *f=(Freeze){true,time,mask,reading}; }
typedef struct { uint32_t count; bool previous; } Edges;
static inline void edge(Edges *e,bool active){ if(active && !e->previous && e->count<UINT32_MAX) ++e->count; e->previous=active; }
typedef struct { bool pending,active; uint32_t since; } Timed;
static inline bool timed(Timed *t,bool bad,uint32_t now,uint32_t delay){
    if(!bad){*t=(Timed){0}; return false;}
    if(!t->pending){t->pending=true; t->since=now;}
    if(now-t->since>=delay)t->active=true;
    return t->active;
}
typedef struct { unsigned attempts; uint32_t since,wait; } Recovery;
static inline bool retry(Recovery *r,uint32_t now){
    if(r->attempts>=4U || now-r->since<r->wait) return false;
    ++r->attempts; r->since=now; r->wait=UINT32_C(100)<<(r->attempts-1U); return true;
}
static inline bool permit(bool command,bool initialized,bool fresh,bool interlock,uint32_t faults){return command && initialized && fresh && interlock && faults==0U;}
typedef struct { uint32_t start, votes; } Health;
/* Evaluate one completed window; late polling cannot certify missed windows. */
static inline bool vote_poll(Health *h,uint32_t now,uint32_t period,uint32_t required){
    if(!period || now-h->start<period) return false;
    bool ok=(now-h->start)/period==1U && (h->votes & required)==required;
    h->start=now; h->votes=0; return ok;
}
#endif
