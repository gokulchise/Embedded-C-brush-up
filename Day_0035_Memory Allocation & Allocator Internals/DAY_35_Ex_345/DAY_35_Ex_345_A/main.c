#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef struct {uint8_t *p;size_t n,limit;} Budget;
static bool replace(Budget *b,size_t n,bool inject_failure)
{
    if(!b||!n||b->n>b->limit||n>b->limit-b->n||inject_failure)return false;
    uint8_t *p=malloc(n);if(!p)return false;
    memset(p,0,n);if(b->n)memcpy(p,b->p,b->n<n?b->n:n);
    free(b->p);b->p=p;b->n=n;return true;
}
int main(void){Budget b={NULL,0,16};assert(replace(&b,6,false));b.p[0]=42;assert(!replace(&b,11,false)&&b.n==6&&b.p[0]==42);assert(!replace(&b,8,true)&&b.n==6&&b.p[0]==42);assert(replace(&b,10,false)&&b.n==10&&b.p[0]==42&&b.p[9]==0);printf("Budget=%zu live=%zu; rollback and peak limit: PASS\n",b.limit,b.n);free(b.p);}

