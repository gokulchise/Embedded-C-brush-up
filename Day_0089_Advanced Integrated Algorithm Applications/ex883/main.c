#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Transactional sorted-table batch update */
typedef struct{unsigned id;int val;} Record;
static bool apply(Record a[4],const Record *u,size_t n){if(n>4||(!u&&n))return false;Record t[4];memcpy(t,a,sizeof t);for(size_t i=0;i<n;i++){size_t l=0,r=4;while(l<r){size_t m=l+(r-l)/2;if(t[m].id<u[i].id)l=m+1;else r=m;}if(l==4||t[l].id!=u[i].id)return false;t[l].val=u[i].val;}memcpy(a,t,sizeof t);return true;}

int main(void)
{
for(unsigned x=0;x<25;x++){Record a[]={{0,0},{1,0},{2,0},{3,0}},u[]={{x%5,10},{x/5,20}};bool ok=u[0].id<4&&u[1].id<4;assert(apply(a,u,2)==ok);for(unsigned i=0;i<4;i++){int v=0;if(ok){if(i==u[0].id)v=10;if(i==u[1].id)v=20;}assert(a[i].val==v);}}puts("25 batch configurations; atomic rollback: PASS");
return 0;
}
