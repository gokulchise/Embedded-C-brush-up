#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Bounded acquisition-to-telemetry pipeline */
typedef struct{uint16_t a[4];size_t h,n;} Ring;
static bool push(Ring *r,uint16_t x){if(r->n==4)return false;r->a[(r->h+r->n)%4]=x;++r->n;return true;}
static uint16_t pop(Ring *r){uint16_t x=r->a[r->h];r->h=(r->h+1)%4;--r->n;return x;}
typedef struct{Ring in,out;} Pipe;
static bool submit(Pipe *p,uint16_t v){return v<=4095&&push(&p->in,v);}
static size_t run(Pipe *p,size_t budget){size_t n=0;while(n<budget&&p->in.n&&p->out.n<4){uint16_t x=pop(&p->in);bool ok=push(&p->out,(uint16_t)(((uint32_t)x*3300U)/4095U));assert(ok);++n;}return n;}

int main(void)
{
for(unsigned a=0;a<=4;a++)for(unsigned b=0;b<=4;b++)for(size_t budget=0;budget<=5;budget++){Pipe p={0};for(unsigned i=0;i<a;i++)assert(submit(&p,(uint16_t)(i*1000)));for(unsigned i=0;i<b;i++)assert(push(&p.out,999));size_t expected=budget;if(expected>a)expected=a;if(expected>4-b)expected=4-b;assert(run(&p,budget)==expected&&p.in.n==a-expected&&p.out.n==b+expected);for(unsigned i=0;i<b;i++)assert(pop(&p.out)==999);for(size_t i=0;i<expected;i++)assert(pop(&p.out)==(uint16_t)(i*1000*3300/4095));for(size_t i=expected;i<a;i++)assert(pop(&p.in)==i*1000);assert(!submit(&p,4096));}
puts("150 pipeline states; budget/backpressure/FIFO: PASS");
return 0;
}
