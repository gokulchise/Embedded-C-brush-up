/* Exercise 716: Capstone: stable priority event dispatcher */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
enum { CAP=16 };
typedef struct { int priority; unsigned id; uint32_t seq; } Event;
typedef struct { Event a[CAP]; size_t n; uint32_t next; } Heap;
/* Larger priority first; equal priorities use earlier admission. */
static inline bool better(Event a,Event b) { return a.priority>b.priority || (a.priority==b.priority && a.seq<b.seq); }
static inline void swap(Event *a,Event *b) { Event t=*a; *a=*b; *b=t; }
static inline void up(Heap *h,size_t i) { while(i) { size_t p=(i-1)/2; if(!better(h->a[i],h->a[p])) break; swap(&h->a[i],&h->a[p]); i=p; } }
static inline void down(Heap *h,size_t i) {
    while(i<h->n/2) { size_t c=2*i+1; if(c+1<h->n && better(h->a[c+1],h->a[c])) ++c;
        if(!better(h->a[c],h->a[i])) break;
        swap(&h->a[i],&h->a[c]); i=c;
    }
}
static inline bool push(Heap *h,int p,unsigned id) {
    if(h->n==CAP||h->next==UINT32_MAX) return false;
    size_t i=h->n++; h->a[i]=(Event){p,id,h->next++}; up(h,i); return true;
}
static inline bool peek(const Heap *h,Event *e) { if(!h->n||!e) return false; *e=h->a[0]; return true; }
static inline bool pop(Heap *h,Event *e) {
    if(!peek(h,e)) return false;
    --h->n; if(h->n) { h->a[0]=h->a[h->n]; down(h,0); } return true;
}
static inline bool valid(const Heap *h) {
    if(h->n>CAP) return false;
    for(size_t i=1;i<h->n;++i) if(better(h->a[i],h->a[(i-1)/2])) return false;
    return true;
}
static inline void build(Heap *h) { for(size_t i=h->n/2;i>0;--i) down(h,i-1); }
static inline bool remove_at(Heap *h,size_t i,Event *out) {
    if(i>=h->n||!out) return false;
    *out=h->a[i]; --h->n;
    if(i<h->n) { h->a[i]=h->a[h->n]; if(i&&better(h->a[i],h->a[(i-1)/2])) up(h,i); else down(h,i); }
    return true;
}
static inline bool update(Heap *h,size_t i,int p) {
    if(i>=h->n) return false;
    h->a[i].priority=p;
    if(i&&better(h->a[i],h->a[(i-1)/2])) up(h,i); else down(h,i); return true;
}

int main(void) {
    unsigned checks=0; for(unsigned code=0;code<6561;++code) { Heap h={0}; Event ref[4]; size_t n=0; unsigned d=code; for(unsigned step=0;step<8;++step) { unsigned op=d%3U; d/=3U; if(op<2) { if(n<4) { assert(push(&h,(int)op,step)); ref[n++]=(Event){(int)op,step,0}; } else { /* Admission limit is stricter than physical heap capacity. */ assert(h.n==4); } } else { Event e; assert(pop(&h,&e)==(n!=0)); if(n) { size_t b=0; for(size_t j=1;j<n;++j) if(ref[j].priority>ref[b].priority) b=j; assert(e.id==ref[b].id&&e.priority==ref[b].priority); for(size_t j=b+1;j<n;++j) ref[j-1]=ref[j]; --n; } } assert(h.n==n&&valid(&h)); if(n) { Event e; size_t b=0; for(size_t j=1;j<n;++j) if(ref[j].priority>ref[b].priority) b=j; assert(peek(&h,&e)&&e.id==ref[b].id); } ++checks; } } Heap full={0}; for(unsigned i=0;i<CAP;++i) assert(push(&full,0,i)); assert(!push(&full,1,99)); printf("6561 histories; %u dispatch states; physical full rejection: PASS\n",checks);
    return 0;
}
