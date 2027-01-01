#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* FIFO reference-model verification */
typedef struct{int a[3];size_t h,n;} Ring;
static bool push(Ring *q,int v){if(q->n==3)return false;q->a[(q->h+q->n)%3]=v;++q->n;return true;}
static bool pop(Ring *q,int *v){if(!q->n)return false;*v=q->a[q->h];q->h=(q->h+1)%3;--q->n;return true;}

int main(void)
{
unsigned checks=0;for(unsigned m=0;m<1024;m++){Ring q={0};int a[3];size_t n=0;for(unsigned i=0;i<10;i++){if(m&(1U<<i)){bool ok=n<3;assert(push(&q,(int)i)==ok);if(ok)a[n++]=(int)i;}else{int v=-1;assert(pop(&q,&v)==(n>0));if(n){assert(v==a[0]);--n;memmove(a,a+1,n*sizeof *a);}else assert(v==-1);}assert(q.n==n);for(size_t j=0;j<n;j++)assert(q.a[(q.h+j)%3]==a[j]);++checks;}}printf("%u FIFO state checks: PASS\n",checks);
return 0;
}
