/* Exercise 676: Capstone: Transactional variable-length packet queue */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum{CAP=12,MAX=5};typedef struct{uint8_t a[CAP];size_t h,n;}Queue;
static bool enqueue(Queue*q,const uint8_t*p,size_t len){if(!p||!len||len>MAX||len+1>CAP-q->n)return false;size_t tail=(q->h+q->n)%CAP;q->a[tail]=(uint8_t)len;for(size_t i=0;i<len;++i)q->a[(tail+1+i)%CAP]=p[i];q->n+=len+1;return true;}
static bool dequeue(Queue*q,uint8_t*p,size_t cap,size_t*len){if(!q->n||!p||!len)return false;size_t k=q->a[q->h];if(!k||k>MAX||k+1>q->n||k>cap)return false;for(size_t i=0;i<k;++i)p[i]=q->a[(q->h+1+i)%CAP];q->h=(q->h+k+1)%CAP;q->n-=k+1;*len=k;return true;}
typedef struct{uint8_t a[MAX];size_t n;}Packet;
int main(void){for(unsigned h=0;h<2187U;++h){Queue q={0};Packet ref[CAP];size_t count=0,used=0;unsigned d=h;for(unsigned i=0;i<7;++i){unsigned op=d%3U;d/=3U;if(op<2){Packet p={.n=op?MAX:1};for(size_t j=0;j<p.n;++j)p.a[j]=(uint8_t)(i*10U+j);bool ok=enqueue(&q,p.a,p.n);assert(ok==(used+p.n+1<=CAP));if(ok){ref[count++]=p;used+=p.n+1;}}else{uint8_t out[MAX]={0};size_t len=99;assert(!dequeue(&q,out,0,&len)&&len==99);bool ok=dequeue(&q,out,sizeof out,&len);assert(ok==(count>0));if(ok){assert(len==ref[0].n&&memcmp(out,ref[0].a,len)==0);used-=len+1;--count;memmove(ref,ref+1,count*sizeof *ref);}else assert(len==99);}assert(q.n==used&&q.h<CAP);}assert(!enqueue(&q,NULL,0));}puts("2187 histories; 15309 packet FIFO checks; rollback: PASS");}
