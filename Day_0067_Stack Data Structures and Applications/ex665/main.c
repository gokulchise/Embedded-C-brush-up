/* Exercise 665: Stack using a preallocated linked pool */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum{CAP=4,NIL=CAP};typedef struct{int v;unsigned next;}Node;typedef struct{Node a[CAP];unsigned top,free;}Stack;
static void init(Stack*s){s->top=NIL;s->free=0;for(unsigned i=0;i<CAP;++i)s->a[i].next=i+1;}
static bool push(Stack*s,int v){if(s->free==NIL)return false;unsigned i=s->free;s->free=s->a[i].next;s->a[i]=(Node){v,s->top};s->top=i;return true;}
static bool pop(Stack*s,int*v){if(s->top==NIL||!v)return false;unsigned i=s->top;*v=s->a[i].v;s->top=s->a[i].next;s->a[i].next=s->free;s->free=i;return true;}
static void invariant(const Stack*s){unsigned seen=0;for(unsigned pass=0;pass<2;++pass){unsigned i=pass?s->free:s->top;while(i!=NIL){assert(i<CAP&&!(seen&(1U<<i)));seen|=1U<<i;i=s->a[i].next;}}assert(seen==15U);}
int main(void){for(unsigned h=0;h<256U;++h){Stack s={0};init(&s);int ref[CAP],v;size_t n=0;for(unsigned i=0;i<8;++i){if(h&(1U<<i)){bool ok=push(&s,(int)i);assert(ok==(n<CAP));if(ok)ref[n++]=(int)i;}else{bool ok=pop(&s,&v);assert(ok==(n>0));if(ok)assert(v==ref[--n]);}invariant(&s);}}puts("256 histories; 2048 pool invariant checks: PASS");}
