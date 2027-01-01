#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {CAP=3, NIL=CAP};
typedef struct {unsigned value,next;} Slot;
typedef struct {Slot slot[CAP];unsigned head,tail,free;} Queue;
static void init(Queue *q){q->head=q->tail=NIL;q->free=0;for(unsigned i=0;i<CAP;++i)q->slot[i]=(Slot){0,i+1};}
static bool push(Queue *q,unsigned value){
    if(q->free==NIL)return false;
    unsigned i=q->free;q->free=q->slot[i].next;q->slot[i]=(Slot){value,NIL};
    if(q->tail==NIL)q->head=i;else q->slot[q->tail].next=i;
    q->tail=i;return true;
}
static bool pop(Queue *q,unsigned *out){
    if(q->head==NIL || !out)return false;
    unsigned i=q->head;*out=q->slot[i].value;q->head=q->slot[i].next;
    if(q->head==NIL)q->tail=NIL;
    q->slot[i].next=q->free;q->free=i;return true;
}
static void verify(const Queue *q,const unsigned *ref,unsigned n){
    bool seen[CAP]={false};unsigned i=q->head,k=0,last=NIL;
    while(i!=NIL){assert(i<CAP&&!seen[i]&&k<n);seen[i]=true;assert(q->slot[i].value==ref[k++]);last=i;i=q->slot[i].next;}
    assert(k==n&&last==q->tail);
    i=q->free;while(i!=NIL){assert(i<CAP&&!seen[i]);seen[i]=true;i=q->slot[i].next;}
    for(i=0;i<CAP;++i)assert(seen[i]);
}

int main(void){unsigned transitions=0;
    for(unsigned h=0;h<6561;++h){Queue q;init(&q);unsigned ref[CAP]={0},n=0,x=h;
        for(unsigned j=0;j<8;++j){unsigned e=x%3U;x/=3U;
            if(e<2){unsigned v=e==0?10U:20U;bool ok=push(&q,v);assert(ok==(n<CAP));if(ok)ref[n++]=v;}
            else{unsigned v=99;bool ok=pop(&q,&v);assert(ok==(n>0));if(ok){assert(v==ref[0]);for(unsigned k=1;k<n;++k)ref[k-1]=ref[k];--n;}else assert(v==99);}
            verify(&q,ref,n);++transitions;
        }
    }printf("6561 histories; %u FIFO and pool invariant checks passed.\n",transitions);return 0;
}
