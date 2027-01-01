#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
#define N 4U
typedef struct{uint16_t a[N];size_t next,n;uint32_t sum;} Rolling;
static void push(Rolling *r,uint16_t v){ if(r->n==N)r->sum-=r->a[r->next];else ++r->n;
    r->a[r->next]=v;r->sum+=v;r->next=(r->next+1U)%N; }
int main(void){Rolling r={0};const uint16_t a[]={10,20,30,40,50,65535,65535,65535,65535};
    for(size_t i=0;i<sizeof a/sizeof a[0];++i){push(&r,a[i]);uint32_t ref=0;size_t start=i>=N?i-N+1U:0;for(size_t j=start;j<=i;++j)ref+=a[j];CHECK(r.sum==ref);if(i<5)printf("sum=%" PRIu32 "\n",r.sum);}
    CHECK(r.sum==UINT32_C(262140));puts("Rolling sum/reference: PASS");}
