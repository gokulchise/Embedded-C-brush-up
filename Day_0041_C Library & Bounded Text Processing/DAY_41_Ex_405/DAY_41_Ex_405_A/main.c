#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
static int compare(const void *a,const void *b){int32_t x=*(const int32_t *)a,y=*(const int32_t *)b;return (x>y)-(x<y);}
int main(void){int32_t a[]={INT32_MAX,0,INT32_MIN,365,-5};size_t n=sizeof a/sizeof a[0];qsort(a,n,sizeof a[0],compare);for(size_t i=1;i<n;++i)assert(a[i-1]<=a[i]);int32_t key=365;const int32_t *p=bsearch(&key,a,n,sizeof a[0],compare);assert(p&&*p==key);key=9;assert(!bsearch(&key,a,n,sizeof a[0],compare));printf("Sorted extremes; found 365; missing key rejected: PASS\n");}
