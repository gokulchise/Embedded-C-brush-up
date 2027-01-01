/* Exercise 670: Transactional bulk FIFO insertion */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum{CAP=8};typedef struct{uint8_t a[CAP];size_t h,n;}Ring;
static bool write_block(Ring*q,const uint8_t*p,size_t k){if(k>CAP-q->n||(!p&&k))return false;for(size_t i=0;i<k;++i)q->a[(q->h+q->n+i)%CAP]=p[i];q->n+=k;return true;}
int main(void){const uint8_t p[8]={1,2,3,4,5,6,7,8};unsigned cases=0;for(size_t h=0;h<CAP;++h)for(size_t n=0;n<=CAP;++n)for(size_t k=0;k<=CAP;++k){Ring q={.h=h,.n=n};Ring old=q;bool ok=write_block(&q,p,k);assert(ok==(k<=CAP-n));if(ok){assert(q.n==n+k);for(size_t i=0;i<k;++i)assert(q.a[(h+n+i)%CAP]==p[i]);}else assert(q.n==old.n&&q.h==old.h&&memcmp(q.a,old.a,CAP)==0);++cases;}printf("%u bulk admission cases: PASS\n",cases);}
