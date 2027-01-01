#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
static bool build(const uint16_t *a,size_t n,uint64_t *p,size_t cap){
    if(!p||n>=cap||(n&&!a)||n>UINT64_MAX/UINT16_MAX)return false;
    p[0]=0;for(size_t i=0;i<n;++i)p[i+1]=p[i]+a[i];return true;
}
static bool range(const uint64_t *p,size_t n,size_t l,size_t r,uint64_t *out){
    if(!p||!out||l>r||r>n)return false;
    *out=p[r]-p[l];return true;
}
int main(void){const uint16_t a[]={10,20,30,40,50};uint64_t p[6],v;
    CHECK(build(a,5,p,6));CHECK(range(p,5,1,4,&v)&&v==90);printf("[1,4) sum=%" PRIu64 "\n",v);
    for(size_t l=0;l<=5;++l)for(size_t r=l;r<=5;++r){uint64_t ref=0;for(size_t i=l;i<r;++i)ref+=a[i];CHECK(range(p,5,l,r,&v)&&v==ref);}
    v=123;CHECK(!range(p,5,4,3,&v)&&v==123);CHECK(!build(a,5,p,5));puts("21 ranges and capacity: PASS");}
