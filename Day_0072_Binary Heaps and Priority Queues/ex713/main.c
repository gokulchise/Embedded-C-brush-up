/* Exercise 713: Heap-based sorted stream merge */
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
    const int s[3][4]={{9,6,3,0},{11,7,4,1},{10,8,5,2}}; size_t pos[3]={0}; Heap h={0}; for(unsigned i=0;i<3;++i) assert(push(&h,s[i][0],i)); for(int k=11;k>=0;--k) { Event e; assert(pop(&h,&e)&&e.priority==k); unsigned i=e.id; if(++pos[i]<4) assert(push(&h,s[i][pos[i]],i)); } assert(h.n==0); puts("12 merged samples in descending order: PASS");
    return 0;
}
