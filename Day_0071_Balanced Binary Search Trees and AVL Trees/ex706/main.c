/* Exercise 706: Capstone: dynamic sensor threshold registry */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
enum { CAP=32, NIL=-1 };
typedef struct { int key,l,r,h,n; bool used; } Node;
typedef struct { Node a[CAP]; int root; } Tree;
static inline void init(Tree *t) { *t=(Tree){.root=NIL}; }
static inline int height(const Tree *t,int i) { return i==NIL?0:t->a[i].h; }
static inline int count(const Tree *t,int i) { return i==NIL?0:t->a[i].n; }
static inline void fix(Tree *t,int i) {
    Node *p=&t->a[i]; int l=height(t,p->l),r=height(t,p->r);
    p->h=1+(l>r?l:r); p->n=1+count(t,p->l)+count(t,p->r);
}
static inline int left(Tree *t,int x) {
    int y=t->a[x].r; t->a[x].r=t->a[y].l; t->a[y].l=x;
    fix(t,x); fix(t,y); return y;
}
static inline int right(Tree *t,int x) {
    int y=t->a[x].l; t->a[x].l=t->a[y].r; t->a[y].r=x;
    fix(t,x); fix(t,y); return y;
}
static inline int balance(const Tree *t,int x) { return height(t,t->a[x].l)-height(t,t->a[x].r); }
static inline int rebalance(Tree *t,int x) {
    fix(t,x); int b=balance(t,x);
    if(b>1) { if(balance(t,t->a[x].l)<0) t->a[x].l=left(t,t->a[x].l); return right(t,x); }
    if(b<-1) { if(balance(t,t->a[x].r)>0) t->a[x].r=right(t,t->a[x].r); return left(t,x); }
    return x;
}
static inline int find(const Tree *t,int k) {
    int i=t->root; while(i!=NIL && t->a[i].key!=k) i=k<t->a[i].key?t->a[i].l:t->a[i].r; return i;
}
static inline int attach(Tree *t,int x,int i) {
    if(x==NIL) return i;
    if(t->a[i].key<t->a[x].key) t->a[x].l=attach(t,t->a[x].l,i);
    else t->a[x].r=attach(t,t->a[x].r,i);
    return rebalance(t,x);
}
static inline bool insert(Tree *t,int k) {
    if(find(t,k)!=NIL) return false;
    for(int i=0;i<CAP;++i) if(!t->a[i].used) {
        t->a[i]=(Node){k,NIL,NIL,1,1,true}; t->root=attach(t,t->root,i); return true;
    } return false;
}
static inline int erase_at(Tree *t,int x,int k) {
    if(k<t->a[x].key) t->a[x].l=erase_at(t,t->a[x].l,k);
    else if(k>t->a[x].key) t->a[x].r=erase_at(t,t->a[x].r,k);
    else {
        if(t->a[x].l==NIL || t->a[x].r==NIL) {
            int y=t->a[x].l!=NIL?t->a[x].l:t->a[x].r; t->a[x].used=false; return y;
        }
        int y=t->a[x].r; while(t->a[y].l!=NIL) y=t->a[y].l;
        t->a[x].key=t->a[y].key; t->a[x].r=erase_at(t,t->a[x].r,t->a[y].key);
    } return rebalance(t,x);
}
static inline bool erase(Tree *t,int k) {
    if(find(t,k)==NIL) return false;
    t->root=erase_at(t,t->root,k); return true;
}
static inline int rank(const Tree *t,int k) {
    int x=t->root,n=0; while(x!=NIL) { const Node *p=&t->a[x];
        if(k<=p->key) x=p->l; else { n+=1+count(t,p->l); x=p->r; }
    } return n;
}
static inline bool select_key(const Tree *t,int r,int *out) {
    if(r<0||r>=count(t,t->root)) return false;
    int x=t->root; while(x!=NIL) { const Node *p=&t->a[x]; int n=count(t,p->l);
        if(r==n) { *out=p->key; return true; }
        if(r<n) x=p->l; else { r-=n+1; x=p->r; }
    } return false;
}
static inline bool ceiling(const Tree *t,int k,int *out) {
    int x=t->root,b=NIL; while(x!=NIL) { if(t->a[x].key>=k) { b=x; x=t->a[x].l; } else x=t->a[x].r; }
    if(b==NIL) return false;
    *out=t->a[b].key; return true;
}
/* Independent recursive invariant check; valid links are checked before dereference. */
static inline bool check_node(const Tree *t,int x,int64_t lo,int64_t hi,bool seen[CAP],int *h,int *n) {
    if(x==NIL) { *h=0; *n=0; return true; }
    if(x<0||x>=CAP||seen[x]||!t->a[x].used) return false;
    seen[x]=true; const Node *p=&t->a[x];
    if(p->key<=lo||p->key>=hi) return false;
    int lh,rh,ln,rn;
    if(!check_node(t,p->l,lo,p->key,seen,&lh,&ln)||!check_node(t,p->r,p->key,hi,seen,&rh,&rn)) return false;
    *h=1+(lh>rh?lh:rh); *n=1+ln+rn;
    return lh-rh<=1 && rh-lh<=1 && p->h==*h && p->n==*n;
}
static inline bool valid(const Tree *t) {
    bool seen[CAP]={false}; int h,n;
    if(!check_node(t,t->root,INT64_MIN,INT64_MAX,seen,&h,&n)) return false;
    for(int i=0;i<CAP;++i) if(seen[i]!=t->a[i].used) return false;
    return true;
}

int main(void) {
    unsigned checks=0; for(unsigned h=0;h<262144U;++h) { Tree t; init(&t); bool present[4]={false}; unsigned digits=h; for(unsigned step=0;step<6;++step) { unsigned e=digits%8U; digits/=8U; int k=(int)(e/2U); if(e%2U==0) { assert(insert(&t,k)==!present[k]); present[k]=true; } else { assert(erase(&t,k)==present[k]); present[k]=false; } assert(valid(&t)); int n=0; for(int j=0;j<4;++j) { assert(rank(&t,j)==n); assert((find(&t,j)!=NIL)==present[j]); if(present[j]) { int v=-1; assert(select_key(&t,n,&v)&&v==j); ++n; } } assert(count(&t,t.root)==n); ++checks; } } printf("262144 histories; %u registry states: PASS\n",checks);
    return 0;
}
